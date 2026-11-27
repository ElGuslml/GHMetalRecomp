// GH Metallica: the D3D fence stamps written where the page watches do not see them (GH Warriors of Rock's
// src/fence_stamps.cpp, ported).
//
// When SetStreamSource (sub_821C49A8) or SetIndices (sub_821C4B50) unbinds a vertex or index buffer (or SetTexture,
// sub_821BFA10, a texture), D3D writes the device's current fence (+10908) into the buffer's header (resource + 8), to
// know later when the GPU is done with it.
// The game keeps those headers in physical memory, next to vertex data and inside textures' packed mip tails, and the
// renderers watch physical memory for the game's writes: each stamp on a watched page faults (on the game's render
// thread) and invalidates the page, which is then uploaded, protected or hashed again; a page stamped every frame is
// left unwatched (NativeXRenderer D97) and compared at every request. Both functions are GH Warriors of Rock's
// instruction for instruction (its 0x822D4CC0 / 0x822D4E68, other device offsets elsewhere): there, 85 % of the
// writes that faulted in a song were these two stores, and none of 42 million vertex and index ranges the draws read
// held a word stamped in the last 20 ms (GHWoRRecomp's local_docs/31).
//
// The hooks write the stamp through the host view of physical memory the watches never protect (the one the SDK's
// data providers write through) and skip the game's store: the same bytes in the same memory, read back by D3D's own
// checks through its view, without a fault or an invalidation. No GPU work reads a resource's header; a real write to
// the page (new vertex data) still faults and uploads it, the current stamp with it. ghmetallica_fence_stamps_unwatched
// = false stores as the game does.

#include <rex/cvar.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <bit>
#include <cstdint>

REXCVAR_DEFINE_BOOL(ghmetallica_fence_stamps_unwatched, true, "GHMetallica",
                    "The fence D3D writes into a vertex or index buffer's or a texture's header when SetStreamSource, "
                    "SetIndices or SetTexture unbinds it is written where the renderers' page watches do not see it: no "
                    "fault, and the page is not uploaded or compared again for it. false = the game's own store");

namespace {

// Writes `value` at `address` (guest virtual) through the physical view; false if it is not in physical memory (no
// watch there: the game's store does it).
bool StoreUnwatched(uint32_t address, uint32_t value) {
  if (!REXCVAR_GET(ghmetallica_fence_stamps_unwatched)) {
    return false;
  }
  auto* kernel = rex::system::kernel_state();
  rex::memory::Memory* memory = kernel ? kernel->memory() : nullptr;
  if (!memory) {
    return false;
  }
  if ((address & 3) != 0) {
    return false;
  }
  const uint32_t physical = memory->GetPhysicalAddress(address);
  if (physical == UINT32_MAX) {
    return false;
  }
  *memory->TranslatePhysical<uint32_t*>(physical) = std::byteswap(value);  // guest memory is big-endian
  return true;
}

}  // namespace

// stw r11,8(r28) at 0x821C4A38 (SetStreamSource: the stream's previous vertex buffer).
bool GHMetallicaStreamFenceHook(PPCRegister& r11, PPCRegister& r28) { return StoreUnwatched(r28.u32 + 8, r11.u32); }

// stw r11,8(r30) at 0x821C4B7C (SetIndices: the previous index buffer).
bool GHMetallicaIndicesFenceHook(PPCRegister& r11, PPCRegister& r30) { return StoreUnwatched(r30.u32 + 8, r11.u32); }

// stw r11,8(r28) at 0x821BFB2C (SetTexture, sub_821BFA10: the sampler's previous texture; GH Warriors of Rock's
// 0x822D862C and GH5's 0x82314614 instruction for instruction, its performance plan's Phase 3; local_docs/56). The
// texture's header shares its page with texture data and the packed mip tails' free space, so the stamp faulted on a
// watched texture page and invalidated it (GH Warriors of Rock: texture loads 0.5-1 a frame to none).
bool GHMetallicaTextureFenceHook(PPCRegister& r11, PPCRegister& r28) { return StoreUnwatched(r28.u32 + 8, r11.u32); }
