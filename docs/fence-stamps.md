# D3D's fence stamps and the renderers' page watches

**Symptom.** The renderers check and copy far more of the game's memory than it really changes: in a song with
NativeXRenderer about 500 copies into its memory a frame (about 4 MB), most of them for a few bytes. It costs the
renderer's thread time, and the game's render thread faults on memory the renderers watch.

**Cause.** When `SetStreamSource` or `SetIndices` unbinds a vertex or index buffer, the game's Direct3D writes the
device's current fence into the buffer's header (`stw r11,8(r28)` at `0x821C4A38`, `stw r11,8(r30)` at `0x821C4B7C`),
to know later when the GPU is done with it. The game keeps those headers in physical memory, right before their
vertex data and inside textures' unused packed mip tiles, and both renderers watch physical memory for the game's
writes. Each stamp on a watched page costs a fault on the game's render thread and makes the page (and the textures
there) look changed; a page stamped every frame is left unwatched and compared at every use. The two functions are
GH Warriors of Rock's instruction for instruction, where these two stores were 85 % of the writes that faulted in a
song (its `docs/fence-stamps.md`).

**Fix** (`src/fence_stamps.cpp`, two `[[midasm_hook]]`s in `ghmetallica_functions.toml`, GH Warriors of Rock's ported).
The hooks write the same fence into the same memory through the host view of physical memory that the watches do not
protect, and skip the game's store. Direct3D reads the fence back through its view as before. No GPU work reads a
resource's header: in GH Warriors of Rock none of 42 million vertex and index ranges the draws read in a song held a
word stamped in the last 20 ms. A real write to the page still faults and uploads it. In GH Warriors of Rock at 240 FPS:
copies 644 -> 231 a frame, the renderer's thread 3.65 -> 3.00 ms a frame. Here, in Gustavo's pyro song at 3440x1440
and 160 FPS (NativeXRenderer, its record thread on, the same song before and after): copies 433 -> 125 a frame, the
memory copied 3.7 -> 2.3 MB a frame, the renderer's thread 1.39 -> 1.02 ms a frame (2.73 -> 1.98 us a draw); 160 FPS
either way.

**SetTexture's fence (2026-11-27, GH Warriors of Rock's performance plan, Phase 3; local_docs/56).** SetTexture
(`sub_821BFA10`) writes the same fence into the sampler's previous texture's header at `0x821BFB2C`: its page holds
texture data and packed mip tails, so the stamp faulted on a watched texture page. It goes through the physical view as
the other two (`GHMetallicaTextureFenceHook`, `hooks/draw_stamps.toml`); in GH Warriors of Rock the texture loads went
from 0.5-1 a frame to none. Not measured here yet. GH Warriors of Rock's other store of that phase (a render object's
frame) has no counterpart in this engine.

**Turning it off.** `ghmetallica_fence_stamps_unwatched = false` in `ghmetallica.toml`: the game's own stores.
