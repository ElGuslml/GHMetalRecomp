// This game's own texts (game.h): the first run's screens and the Instruments and gamepad page in the game's spirit
// (GH Metallica's mockup, local_docs/launcher_design), the Game page's switches, where the game shows its DLC, and the
// guitar's functions on the Keyboard and Gamepad pages, in the launcher's languages (English, German, French, Spanish,
// Italian).

#include "game.h"

#include "settings.h"

namespace launcher::game {

const GameTexts& GameTextsFor(uint32_t language) {
  static const GameTexts kEnglish{
      .welcome_title = "Welcome backstage",
      .welcome_text = "Before you hit the stage, the game has to be installed. The launcher extracts its files from "
                      "your Xbox 360 ISO; you only have to do this once.",
      .toggles = {
          "Bloom", "The glow around lights and bright surfaces.",
          "Depth of field", "The background blurred behind what is in focus.",
          "Color correction", "Each venue's look; off turns the grain off too.",
          "Film grain", "The grain over the image. Needs the color correction.",
          "Vignette", "Darker corners, where a venue turns it on.",
          "Ink blotches", "The ink effect a song adds over the image.",
          "Skip the intro videos", "The game starts at its title screen, without the logos and the intro.",
          "Game debug menu", "Neversoft's debug menu in the main menu and the pause menu.",
          "Whammy sound effect", "The whammy bar bends the pitch of your sustained notes.",
          "Lower the track on a miss", "Your part quieter after a miss, as on the console.",
          "Notes at the console's speed", "The notes reach the strike line as fast as at 100 %.",
          "Hit burst", "Flames and sparks on the strike line when you hit a note.",
          "Star Power burst", "The blue burst on a hit while your Star Power is on.",
          "Sustain sparks", "The sparks on the strike line while you hold a long note.",
          "Open note and kick wave", "The wave across the highway on an open note or a kick.",
          "Infinite front-end", "HOPOs and taps fretted early count as they reach the window.",
      },
      .toggle_help = {
          "The halo of light around the stage's lights, the pyrotechnics and the brightest surfaces. Off, the image is sharper and flatter.",
          "Blurs the background in some camera shots and behind the menus and the pause menu, as a camera's lens does. Off, everything stays sharp.",
          "The brightness, contrast and saturation each venue sets, the fades to black and the grey image while the rock meter is red. Off, the colors are the scene's own and the film grain goes off with it: without this pass the grain is far stronger.",
          "A fine moving grain over the image, as on film. It only shows with the color correction on.",
          "Darkens the corners of the image in the venues and moments that use it.",
          "The black ink blotches the game paints over the image during a song.",
          "Skips the Activision, RedOctane and Neversoft logos and the game's intro video at each start, and the legal notice's wait once the game has loaded: the game opens at its title screen, \"Press any button to rock\".",
          "Adds a Debug Menu item to the main menu and the pause menu: the menu the game's developers used (Unlock All, Skip Into Song, the bot, the song's time, the venue, the FPS, ...). Its texts are in English, some items do nothing without the developers' tools, and Unlock All and the money items change your save as playing does.",
          "On, as on the console, moving the whammy bar on a sustained note bends your instrument's pitch. Off, the note keeps its pitch; the whammy bar still wobbles the note on the highway and still fills Star Power on Star Power notes.",
          "On, as on the console, a missed note or a strum without one lowers your instrument's track until you hit a note again; the volume under it says how much is left (0 % silences it). Off, your track never changes.",
          "With a perspective other than 100 %, the notes take the same time to cross the highway, so they reach the strike line slower below 100 % (about a fifth slower at 75 %) and faster above it. On, the time on the highway changes with the perspective so they reach it at the console's speed: below 100 % each note shows for less time (on Expert 1.18 s instead of 1.5 at 75 %; a longer highway gives it back), above 100 % for longer. The game's Hyperspeed works on top of it as usual. With two or more players their highways' own perspectives make the notes a little faster than on the console (4-7 % at 75 %). Off, the console's times.",
          "On, as on the console, every note you hit bursts into flames and sparks on the strike line. Off, the note simply disappears and the strike line stays calmer. Star Power's blue burst has a switch of its own.",
          "On, as on the console, while your Star Power is on every hit bursts in blue on the strike line. Off, hits show no burst during Star Power; the highway still turns blue.",
          "On, as on the console, sparks fly from the strike line for as long as you hold a sustained note. Off, they do not show; the note, its points and the whammy do not change.",
          "On, as on the console, hitting an open note (or a kick on the drums) sends a wave of light across the strike line. Off, the wave is not drawn.",
          "As in Clone Hero and YARG: hold the fret of a hammer-on, pull-off or tap note before it reaches the strike line and it counts as soon as it enters the hit window, without pressing it again at the right moment. The rest is the game's own: a hammer-on still needs the note before it hit, a strummed note still needs its strum, and a missed note or a strum without a note clears it, so after a miss you fret again. Off, as on the console, the fret must be pressed while the note is inside the window.",
      },
      .choices = {
          "Highway scale", "The note highway's size when you play alone.",
          "Highway length", "Notes seen earlier, from further away.",
          "Highway perspective", "How tilted the highway looks: flatter or steeper.",
          "Highway style", "The look of the highway behind the notes.",
          "Highway opacity", "How much of the venue shows through the highway.",
          "Instrument volume on a miss", "How loud your part stays when you miss a note.",
          "Sustain drop leniency", "How long a long note forgives letting go of its fret.",
      },
      .choice_help = {
          "Makes the note highway smaller or larger when you play alone, anchored at the strike line: the notes, the sidebars, the multiplier and the Star Power meter with it. At 80 % more of the stage shows around it. 100 % is the console's size; with two or more players the game's own sizes stay.",
          "Shows each note that much earlier, as in Clone Hero: the console's highway continues beyond its far end in its own perspective, so it gets a little taller and the extra notes come from further away, while every note still reaches the strike line at the same speed. On Expert a note normally shows 1.5 s before you play it; at 150 %, 2.25 s. The timing to hit the notes does not change. It applies to every player. With a flatter perspective the longer part takes more of the screen. 100 % is the console's highway.",
          "The highway's perspective, as if the camera looked from higher (below 100 %: the far end wider and its notes larger, more of the highway easy to read) or lower (above 100 %: the far end narrower and more compressed). The notes take the same time to cross the highway, so below 100 % they move slower near the strike line (about a fifth slower at 75 %) and above 100 % faster: the switch under it keeps the console's speed, or the game's Hyperspeed makes up for it. The length above continues the same perspective. 100 % is the console's.",
          "Dark is the community's black highway: the highway's picture turned black, so the gems, the sustains and the lines stand out against it.",
          "Below 100 % the venue shows through the note highway: the notes, the lines and the sidebars stay solid. 100 % is the console's opaque highway.",
          "When you miss a note or strum without one, the game mutes your instrument's track until you hit a note again. Here you choose how much of it stays: 0 % mutes it as on the console, 50 % halves it, 100 % keeps it as it was. Guitar and bass; with two players on the same part (they share its track) only 100 % changes it. The drums are not changed.",
          "As in Clone Hero: when you let go of a long note's fret, the note goes on for this long as if you still held it. Let go a moment early to reach the next note, or lift a finger for an instant, and the sustain is not dropped; press the fret again within it and the sustain goes on; if the note ends within it, it counts as held to the end. While it forgives, the note keeps scoring as if held (at most this long each time). Off, as on the console, a sustain ends the moment you let go.",
      },
      .choice_values = {{{}, {}, {}, {"Original", "Dark"}, {}, {"Muted"}, {"Off"}}},
      .done_title = "The stage is yours!",
      .done_text = "The game was installed. Go play now, or first review the video, graphics and instrument settings; "
                   "you can always change them in the launcher.",
      .dlc_where = "The game lists the songs in Quickplay: in the song list, with the blue button.",
      .extracting_title = "Tuning up the stage",
      .extracting_text = "The game is being extracted. It can take a few minutes; do not close the launcher.",
      .keyboard_tap_title = "Strum when a fret is pressed",
      .keyboard_tap_hint = "Each fret key strums as you press it; frets pressed within 20 ms of each other are one chord, one strum.",
      .part_instrument = "Guitar",
      .part_vocals = "Vocals",
  };
  static const GameTexts kGerman{
      .welcome_title = "Willkommen im Backstage",
      .welcome_text = "Bevor es auf die Bühne geht, muss das Spiel installiert werden. Der Launcher entpackt die Dateien "
                      "aus deinem Xbox-360-ISO; das musst du nur einmal tun.",
      .toggles = {
          "Bloom", "Das Leuchten um Lichter und helle Flächen.",
          "Tiefenschärfe", "Der unscharfe Hintergrund hinter dem Fokus.",
          "Farbkorrektur", "Der Look jedes Ortes; aus schaltet auch die Körnung aus.",
          "Filmkörnung", "Die Körnung über dem Bild. Braucht die Farbkorrektur.",
          "Vignette", "Dunklere Ecken, wo ein Ort sie einschaltet.",
          "Tintenflecken", "Der Tinteneffekt, den ein Song über das Bild legt.",
          "Intro-Videos überspringen", "Das Spiel startet am Titelbildschirm, ohne Logos und Intro.",
          "Debug-Menü des Spiels", "Das Debug-Menü von Neversoft im Hauptmenü und im Pausenmenü.",
          "Whammy-Klangeffekt", "Der Whammy-Hebel verbiegt die Tonhöhe gehaltener Noten.",
          "Spur bei Fehlern leiser", "Dein Part nach einem Fehler leiser, wie auf der Konsole.",
          "Noten im Tempo der Konsole", "Die Noten erreichen die Schlaglinie so schnell wie bei 100 %.",
          "Treffer-Explosion", "Flammen und Funken an der Schlaglinie, wenn du eine Note triffst.",
          "Star-Power-Explosion", "Die blaue Explosion bei einem Treffer während Star Power.",
          "Sustain-Funken", "Die Funken an der Schlaglinie, solange du eine lange Note hältst.",
          "Welle bei offenen Noten und Bassdrum", "Die Welle über den Highway bei einer offenen Note oder der Bassdrum.",
          "Unendliches Front-End", "Früh gegriffene HOPOs und Taps zählen, sobald sie ins Fenster kommen.",
      },
      .toggle_help = {
          "Der Lichtschein um die Bühnenlichter, die Pyrotechnik und die hellsten Flächen. Aus wirkt das Bild schärfer und flacher.",
          "Macht den Hintergrund in manchen Kameraeinstellungen sowie hinter den Menüs und dem Pausenmenü unscharf, wie ein Kameraobjektiv. Aus bleibt alles scharf.",
          "Helligkeit, Kontrast und Sättigung jedes Auftrittsortes, die Abblenden ins Schwarze und das graue Bild, solange die Rock-Anzeige rot ist. Aus zeigt die eigenen Farben der Szene, und die Filmkörnung geht mit aus: ohne diesen Durchgang ist sie viel stärker.",
          "Eine feine, bewegte Körnung über dem Bild, wie bei Film. Nur mit eingeschalteter Farbkorrektur sichtbar.",
          "Dunkelt die Bildecken an den Orten und in den Momenten ab, die sie verwenden.",
          "Die schwarzen Tintenflecken, die das Spiel während eines Songs über das Bild malt.",
          "Überspringt bei jedem Start die Logos von Activision, RedOctane und Neversoft und das Intro-Video des Spiels, und nach dem Laden die Wartezeit des rechtlichen Hinweises: Das Spiel öffnet am Titelbildschirm.",
          "Fügt dem Hauptmenü und dem Pausenmenü den Eintrag Debug Menu hinzu: das Menü der Entwickler des Spiels (Unlock All, Skip Into Song, der Bot, die Songzeit, der Auftrittsort, die FPS, ...). Seine Texte sind englisch, manche Einträge tun ohne die Werkzeuge der Entwickler nichts, und Unlock All und die Geld-Einträge ändern deinen Spielstand wie das Spielen.",
          "An, wie auf der Konsole: Bewegst du den Whammy-Hebel auf einer gehaltenen Note, verbiegt er die Tonhöhe deines Instruments. Aus: Die Note behält ihre Tonhöhe; der Whammy-Hebel lässt die Note auf der Bahn weiter wackeln und füllt auf Star-Power-Noten weiter Star Power.",
          "An, wie auf der Konsole: Eine verpasste Note oder ein Anschlag ohne Note macht die Spur deines Instruments leiser, bis du wieder eine Note triffst; die Lautstärke darunter sagt, wie viel bleibt (0 % schaltet sie stumm). Aus: Deine Spur ändert sich nie.",
          "Mit einer Perspektive außer 100 % brauchen die Noten gleich lang über die Bahn, erreichen die Schlaglinie also unter 100 % langsamer (bei 75 % etwa ein Fünftel) und über 100 % schneller. Eingeschaltet ändert sich die Zeit auf der Bahn mit der Perspektive, sodass sie sie im Tempo der Konsole erreichen: Unter 100 % ist jede Note kürzer zu sehen (auf Experte bei 75 % 1,18 s statt 1,5; eine längere Bahn gleicht das aus), über 100 % länger. Hyperspeed im Spiel wirkt wie gewohnt zusätzlich. Mit zwei oder mehr Spielern sind die Noten durch die eigenen Perspektiven ihrer Bahnen etwas schneller als auf der Konsole (4-7 % bei 75 %). Aus: die Zeiten der Konsole.",
          "Ein, wie auf der Konsole: jede getroffene Note explodiert an der Schlaglinie in Flammen und Funken. Aus: die Note verschwindet einfach, und die Schlaglinie bleibt ruhiger. Die blaue Explosion während Star Power hat einen eigenen Schalter.",
          "Ein, wie auf der Konsole: solange deine Star Power läuft, explodiert jeder Treffer blau an der Schlaglinie. Aus: während Star Power gibt es keine Explosion; der Highway wird trotzdem blau.",
          "Ein, wie auf der Konsole: solange du eine lange Note hältst, sprühen Funken von der Schlaglinie. Aus: sie werden nicht gezeigt; die Note, ihre Punkte und der Whammy-Hebel ändern sich nicht.",
          "Ein, wie auf der Konsole: eine offene Note (oder die Bassdrum am Schlagzeug) schickt eine Lichtwelle über die Schlaglinie. Aus: die Welle wird nicht gezeichnet.",
          "Wie in Clone Hero und YARG: Greifst du den Bund einer Hammer-on-, Pull-off- oder Tap-Note, bevor sie die Schlaglinie erreicht, zählt sie, sobald sie ins Trefferfenster kommt, ohne dass du im richtigen Moment erneut drücken musst. Der Rest bleibt wie im Spiel: ein Hammer-on braucht weiterhin die getroffene Note davor, eine Anschlagnote ihren Anschlag, und eine verpasste Note oder ein Anschlag ohne Note löscht es, nach einem Fehler greifst du neu. Aus, wie auf der Konsole, muss der Bund gedrückt werden, während die Note im Fenster ist.",
      },
      .choices = {
          "Notenbahn-Größe", "Die Größe der Notenbahn, wenn du allein spielst.",
          "Notenbahn-Länge", "Noten früher sehen, von weiter her.",
          "Notenbahn-Perspektive", "Wie geneigt die Bahn wirkt: flacher oder steiler.",
          "Notenbahn-Stil", "Das Aussehen der Bahn hinter den Noten.",
          "Deckkraft der Notenbahn", "Wie viel von der Location durch die Bahn scheint.",
          "Instrument-Lautstärke bei Fehlern", "Wie laut deine Spur bleibt, wenn du eine Note verpasst.",
          "Toleranz beim Loslassen langer Noten", "Wie lange eine lange Note das Loslassen ihres Bundes verzeiht.",
      },
      .choice_help = {
          "Macht die Notenbahn kleiner oder größer, wenn du allein spielst, verankert an der Schlaglinie: Noten, Seitenleisten, Multiplikator und Star-Power-Anzeige mit ihr. Bei 80 % ist mehr von der Bühne zu sehen. 100 % ist die Größe der Konsole; mit zwei oder mehr Spielern bleiben die Größen des Spiels.",
          "Zeigt jede Note entsprechend früher, wie in Clone Hero: Die Notenbahn der Konsole setzt sich über ihr fernes Ende hinaus in ihrer eigenen Perspektive fort, wird dadurch etwas höher, und die zusätzlichen Noten kommen von weiter her, während jede Note die Schlaglinie mit derselben Geschwindigkeit erreicht. Auf Experte erscheint eine Note normalerweise 1,5 s, bevor du sie spielst; bei 150 % 2,25 s. Das Timing zum Treffen der Noten ändert sich nicht. Gilt für alle Spieler. Mit einer flacheren Perspektive nimmt der längere Teil mehr vom Bildschirm ein. 100 % ist die Notenbahn der Konsole.",
          "Die Perspektive der Notenbahn, als blicke die Kamera von höher (unter 100 %: das ferne Ende breiter, seine Noten größer, mehr von der Bahn gut lesbar) oder von tiefer (über 100 %: das ferne Ende schmaler und gestauchter). Die Noten brauchen gleich lang über die Bahn, daher bewegen sie sich unter 100 % nahe der Schlaglinie langsamer (bei 75 % etwa ein Fünftel) und über 100 % schneller: Der Schalter darunter behält das Tempo der Konsole, oder Hyperspeed im Spiel gleicht das aus. Die Länge oben setzt dieselbe Perspektive fort. 100 % ist die der Konsole.",
          "Dunkel ist die schwarze Notenbahn der Community: Das Bild der Bahn wird schwarz, sodass Noten, gehaltene Noten und Linien hervorstechen.",
          "Unter 100 % scheint die Location durch die Notenbahn: Noten, Linien und Seitenleisten bleiben deckend. 100 % ist die deckende Bahn der Konsole.",
          "Verpasst du eine Note oder schlägst ohne eine an, schaltet das Spiel die Spur deines Instruments stumm, bis du wieder eine Note triffst. Hier wählst du, wie viel davon bleibt: 0 % schaltet sie stumm wie auf der Konsole, 50 % halbiert sie, 100 % lässt sie, wie sie war. Gitarre und Bass; spielen zwei Spieler denselben Part (sie teilen sich seine Spur), ändert nur 100 % etwas. Das Schlagzeug ändert sich nicht.",
          "Wie in Clone Hero: lässt du den Bund einer langen Note los, läuft sie so lange weiter, als würdest du sie noch halten. Lässt du einen Moment zu früh los, um die nächste Note zu erreichen, oder hebst du einen Finger kurz an, bricht die Note nicht ab; drückst du den Bund in dieser Zeit wieder, geht sie weiter; endet die Note in dieser Zeit, zählt sie als bis zum Ende gehalten. Solange sie verzeiht, zählt die Note weiter Punkte, als würdest du sie halten (höchstens so lange jedes Mal). Aus, wie auf der Konsole, endet eine lange Note in dem Moment, in dem du loslässt.",
      },
      .choice_values = {{{}, {}, {}, {"Original", "Dunkel"}, {}, {"Stumm"}, {"Aus"}}},
      .done_title = "Die Bühne gehört dir!",
      .done_text = "Das Spiel wurde installiert. Leg gleich los oder sieh dir zuerst die Video-, Grafik- und "
                   "Instrumenteinstellungen an; du kannst sie jederzeit im Launcher ändern.",
      .dlc_where = "Das Spiel zeigt die Songs im Schnellspiel: in der Songliste mit der blauen Taste.",
      .extracting_title = "Die Bühne wird gestimmt",
      .extracting_text = "Das Spiel wird entpackt. Das kann ein paar Minuten dauern; schließe den Launcher nicht.",
      .keyboard_tap_title = "Anschlag beim Drücken eines Bunds",
      .keyboard_tap_hint = "Jede Bundtaste schlägt an, wenn du sie drückst; Bünde, die du innerhalb von 20 ms drückst, sind ein Akkord, ein Anschlag.",
      .part_instrument = "Gitarre",
      .part_vocals = "Gesang",
  };
  static const GameTexts kFrench{
      .welcome_title = "Bienvenue en coulisses",
      .welcome_text = "Avant de monter sur scène, il faut installer le jeu. Le launcher extrait ses fichiers de votre ISO "
                      "Xbox 360 ; vous n'aurez à le faire qu'une fois.",
      .toggles = {
          "Bloom", "La lueur autour des lumières et des surfaces claires.",
          "Profondeur de champ", "L'arrière-plan flou derrière le sujet net.",
          "Correction des couleurs", "L'ambiance de chaque salle ; désactivée, le grain l'est aussi.",
          "Grain", "Le grain sur l'image. Nécessite la correction des couleurs.",
          "Vignettage", "Des coins plus sombres, là où une salle l'active.",
          "Taches d'encre", "L'effet d'encre qu'un morceau ajoute sur l'image.",
          "Passer les vidéos d'intro", "Le jeu démarre sur son écran titre, sans les logos ni l'intro.",
          "Menu de débogage du jeu", "Le menu de débogage de Neversoft dans le menu principal et le menu pause.",
          "Effet sonore du vibrato", "La barre de vibrato fait varier la hauteur des notes tenues.",
          "Baisser la piste sur une erreur", "Votre partie moins forte après une erreur, comme sur la console.",
          "Notes à la vitesse de la console", "Les notes arrivent à la ligne de frappe aussi vite qu'à 100 %.",
          "Explosion à la frappe", "Flammes et étincelles sur la ligne de frappe quand vous touchez une note.",
          "Explosion du Star Power", "L'explosion bleue à chaque note touchée pendant le Star Power.",
          "Étincelles des notes tenues", "Les étincelles sur la ligne de frappe pendant une note longue.",
          "Onde des notes ouvertes et de la grosse caisse", "L'onde sur l'autoroute à une note ouverte ou à la grosse caisse.",
          "Front-end infini", "Les HOPO et les taps frettés en avance comptent dès qu'ils entrent dans la fenêtre.",
      },
      .toggle_help = {
          "Le halo autour des lumières de la scène, de la pyrotechnie et des surfaces les plus claires. Désactivé, l'image est plus nette et plus plate.",
          "Floute l'arrière-plan dans certains plans de caméra et derrière les menus et le menu pause, comme un objectif. Désactivée, tout reste net.",
          "La luminosité, le contraste et la saturation de chaque salle, les fondus au noir et l'image grise tant que la jauge rock est dans le rouge. Désactivée, les couleurs sont celles de la scène et le grain s'éteint avec elle : sans cette passe, il est bien plus fort.",
          "Un grain fin et animé sur l'image, comme sur pellicule. Il n'apparaît qu'avec la correction des couleurs activée.",
          "Assombrit les coins de l'image dans les salles et les moments qui l'utilisent.",
          "Les taches d'encre noire que le jeu peint sur l'image pendant un morceau.",
          "Passe à chaque démarrage les logos d'Activision, RedOctane et Neversoft et la vidéo d'intro du jeu, ainsi que l'attente de la mention légale une fois le jeu chargé : le jeu s'ouvre sur son écran titre.",
          "Ajoute l'entrée Debug Menu au menu principal et au menu pause : le menu des développeurs du jeu (Unlock All, Skip Into Song, le bot, le temps du morceau, la salle, les FPS, ...). Ses textes sont en anglais, certaines entrées ne font rien sans les outils des développeurs, et Unlock All et les entrées d'argent modifient votre sauvegarde comme le jeu.",
          "Activé, comme sur la console : bouger la barre de vibrato sur une note tenue fait varier la hauteur de votre instrument. Désactivé, la note garde sa hauteur ; la barre de vibrato fait toujours onduler la note sur la piste et remplit toujours le Star Power sur les notes Star Power.",
          "Activé, comme sur la console : une note ratée ou un grattement sans note baisse la piste de votre instrument jusqu'à la prochaine note réussie ; le volume dessous dit ce qu'il en reste (0 % la coupe). Désactivé, votre piste ne change jamais.",
          "Avec une perspective autre que 100 %, les notes mettent le même temps à parcourir la piste : elles arrivent donc à la ligne de frappe plus lentement sous 100 % (environ un cinquième de moins à 75 %) et plus vite au-dessus. Activé, le temps sur la piste change avec la perspective pour qu'elles y arrivent à la vitesse de la console : sous 100 % chaque note reste visible moins longtemps (en Expert 1,18 s au lieu de 1,5 à 75 % ; une piste plus longue le rend), au-dessus de 100 % plus longtemps. L'Hyperspeed du jeu s'ajoute comme d'habitude. À deux joueurs ou plus, les perspectives propres de leurs pistes rendent les notes un peu plus rapides que sur la console (4 à 7 % à 75 %). Désactivé, les temps de la console.",
          "Activé, comme sur la console, chaque note touchée explose en flammes et en étincelles sur la ligne de frappe. Désactivé, la note disparaît simplement et la ligne de frappe reste plus calme. L'explosion bleue du Star Power a son propre interrupteur.",
          "Activé, comme sur la console, pendant votre Star Power chaque note touchée explose en bleu sur la ligne de frappe. Désactivé, aucune explosion pendant le Star Power ; l'autoroute devient quand même bleue.",
          "Activé, comme sur la console, des étincelles jaillissent de la ligne de frappe tant que vous tenez une note longue. Désactivé, elles ne s'affichent pas ; la note, ses points et le vibrato ne changent pas.",
          "Activé, comme sur la console, une note ouverte (ou la grosse caisse à la batterie) envoie une onde de lumière sur la ligne de frappe. Désactivé, l'onde n'est pas dessinée.",
          "Comme dans Clone Hero et YARG : appuyez sur la frette d'une note hammer-on, pull-off ou tap avant qu'elle n'atteigne la ligne de frappe, et elle compte dès qu'elle entre dans la fenêtre de frappe, sans réappuyer au bon moment. Le reste est celui du jeu : un hammer-on demande toujours la note précédente touchée, une note grattée son grattement, et une note ratée ou un grattement sans note l'efface, donc après une erreur vous frettez de nouveau. Désactivé, comme sur la console, la frette doit être pressée pendant que la note est dans la fenêtre.",
      },
      .choices = {
          "Taille de la piste", "La taille de la piste de notes quand vous jouez seul.",
          "Longueur de la piste", "Les notes vues plus tôt, venant de plus loin.",
          "Perspective de la piste", "L'inclinaison de la piste : plus plate ou plus raide.",
          "Style de la piste", "L'aspect de la piste derrière les notes.",
          "Opacité de la piste", "Ce qu'on voit de la salle à travers la piste.",
          "Volume de l'instrument sur une erreur", "Le volume de votre partie quand vous ratez une note.",
          "Tolérance au relâchement des notes tenues", "Combien de temps une note tenue pardonne qu'on lâche sa frette.",
      },
      .choice_help = {
          "Réduit ou agrandit la piste de notes quand vous jouez seul, ancrée à la ligne de frappe : les notes, les bords, le multiplicateur et la jauge de Star Power avec elle. À 80 %, on voit davantage la scène autour. 100 % est la taille de la console ; à deux joueurs ou plus, les tailles du jeu restent.",
          "Montre chaque note d'autant plus tôt, comme dans Clone Hero : la piste de la console se prolonge au-delà de son bout lointain dans sa propre perspective, elle devient donc un peu plus haute et les notes en plus viennent de plus loin, tandis que chaque note arrive à la ligne de frappe à la même vitesse. En Expert, une note apparaît normalement 1,5 s avant que vous la jouiez ; à 150 %, 2,25 s. Le timing pour toucher les notes ne change pas. S'applique à tous les joueurs. Avec une perspective plus plate, la partie en plus prend davantage d'écran. 100 % est la piste de la console.",
          "La perspective de la piste, comme si la caméra regardait de plus haut (sous 100 % : le bout lointain plus large et ses notes plus grandes, plus de piste facile à lire) ou de plus bas (au-dessus de 100 % : le bout lointain plus étroit et plus tassé). Les notes mettent le même temps à parcourir la piste : sous 100 % elles avancent donc plus lentement près de la ligne de frappe (environ un cinquième de moins à 75 %), et plus vite au-dessus de 100 % ; l'interrupteur dessous garde la vitesse de la console, ou l'Hyperspeed du jeu le compense. La longueur ci-dessus prolonge la même perspective. 100 % est celle de la console.",
          "Sombre est la piste noire de la communauté : l'image de la piste devient noire, pour que les notes, les notes tenues et les lignes ressortent.",
          "Sous 100 %, la salle se voit à travers la piste de notes : les notes, les lignes et les bords restent opaques. 100 % est la piste opaque de la console.",
          "Quand vous ratez une note ou grattez sans note, le jeu coupe la piste de votre instrument jusqu'à la prochaine note réussie. Ici vous choisissez ce qu'il en reste : 0 % la coupe comme sur la console, 50 % la réduit de moitié, 100 % la laisse telle quelle. Guitare et basse ; avec deux joueurs sur la même partie (ils partagent sa piste), seul 100 % la change. La batterie ne change pas.",
          "Comme dans Clone Hero : quand vous lâchez la frette d'une note tenue, la note continue aussi longtemps que si vous la teniez encore. Lâchez un instant trop tôt pour atteindre la note suivante, ou levez un doigt un instant, et la note n'est pas perdue ; appuyez de nouveau sur la frette dans ce délai et elle continue ; si la note se termine dans ce délai, elle compte comme tenue jusqu'au bout. Pendant la tolérance, la note continue de marquer des points comme si elle était tenue (au plus cette durée à chaque fois). Désactivé, comme sur la console, une note tenue s'arrête dès que vous lâchez.",
      },
      .choice_values = {{{}, {}, {}, {"Originale", "Sombre"}, {}, {"Coupé"}, {"Désactivée"}}},
      .done_title = "La scène est à vous !",
      .done_text = "Le jeu a été installé. Allez jouer tout de suite, ou vérifiez d'abord les réglages vidéo, "
                   "graphiques et de vos instruments ; vous pourrez toujours les changer dans le launcher.",
      .dlc_where = "Le jeu affiche les chansons en Partie rapide : dans la liste des chansons, avec le bouton bleu.",
      .extracting_title = "On accorde la scène",
      .extracting_text = "Le jeu est en cours d'extraction. Cela peut prendre quelques minutes ; ne fermez pas le "
                         "launcher.",
      .keyboard_tap_title = "Gratter en appuyant sur une frette",
      .keyboard_tap_hint = "Chaque touche de frette gratte quand vous l'appuyez ; les frettes appuyées à moins de 20 ms d'intervalle forment un accord, un seul grattage.",
      .part_instrument = "Guitare",
      .part_vocals = "Chant",
  };
  static const GameTexts kSpanish{
      .welcome_title = "Bienvenido al backstage",
      .welcome_text = "Antes de subir al escenario hay que instalar el juego. El launcher extrae los archivos desde tu "
                      "ISO de Xbox 360; solo tendrás que hacerlo una vez.",
      .toggles = {
          "Bloom", "El resplandor alrededor de las luces y superficies claras.",
          "Profundidad de campo", "El fondo desenfocado detrás de lo enfocado.",
          "Corrección de color", "El aspecto de cada escenario; al desactivarla se apaga el grano.",
          "Grano de película", "El grano sobre la imagen. Necesita la corrección de color.",
          "Viñeta", "Esquinas más oscuras, donde un escenario la activa.",
          "Manchas de tinta", "El efecto de tinta que una canción añade sobre la imagen.",
          "Saltar los videos de introducción", "El juego empieza en su pantalla de inicio, sin los logos ni la intro.",
          "Menú de depuración del juego", "El menú de depuración de Neversoft en el menú principal y en el de pausa.",
          "Efecto de sonido del whammy", "La palanca de whammy dobla el tono de tus notas largas.",
          "Bajar la pista al fallar", "Tu parte más baja después de fallar, como en la consola.",
          "Notas a la velocidad de la consola", "Las notas llegan a la línea de golpe tan rápido como al 100 %.",
          "Estallido al acertar", "Flamas y chispas en la línea de golpe al acertar una nota.",
          "Estallido de Star Power", "El estallido azul al acertar mientras tu Star Power está activo.",
          "Chispas de las notas largas", "Las chispas en la línea de golpe mientras mantienes una nota larga.",
          "Onda de la nota abierta y del bombo", "La onda sobre el highway al tocar una nota abierta o el bombo.",
          "Infinite front-end", "Los HOPO y taps presionados antes cuentan al entrar en la ventana.",
      },
      .toggle_help = {
          "El halo de luz alrededor de las luces del escenario, la pirotecnia y las superficies más brillantes. Desactivado, la imagen se ve más nítida y plana.",
          "Desenfoca el fondo en algunas tomas de cámara y detrás de los menús y la pausa, como el lente de una cámara. Desactivada, todo se ve nítido.",
          "El brillo, el contraste y la saturación de cada escenario, los fundidos a negro y la imagen gris mientras el medidor de rock está en rojo. Desactivada, se ven los colores propios de la escena y el grano de película se apaga con ella: sin esta pasada el grano es mucho más fuerte.",
          "Un grano fino y en movimiento sobre la imagen, como en una película. Solo se ve con la corrección de color activada.",
          "Oscurece las esquinas de la imagen en los escenarios y momentos que la usan.",
          "Las manchas de tinta negra que el juego pinta sobre la imagen durante una canción.",
          "Salta en cada inicio los logos de Activision, RedOctane y Neversoft y el video de introducción del juego, y la espera del aviso legal una vez que el juego cargó: el juego abre en su pantalla de inicio, \"¡Pulsa un botón para darle caña!\".",
          "Añade la opción Debug Menu al menú principal y al de pausa: el menú que usaban los desarrolladores del juego (Unlock All, Skip Into Song, el bot, el tiempo de la canción, el escenario, los FPS, ...). Sus textos están en inglés, algunas opciones no hacen nada sin las herramientas de los desarrolladores, y Unlock All y las de dinero cambian tu partida guardada como jugar.",
          "Activado, como en la consola, mover la palanca de whammy en una nota larga dobla el tono de tu instrumento. Desactivado, la nota mantiene su tono; la palanca sigue haciendo ondular la nota en el highway y sigue llenando el Star Power en las notas de Star Power.",
          "Activado, como en la consola, una nota fallada o un rasgueo sin nota bajan la pista de tu instrumento hasta que aciertes otra; el volumen de abajo dice cuánto queda (0 % la silencia). Desactivado, tu pista nunca cambia.",
          "Con una perspectiva distinta de 100 % las notas tardan lo mismo en recorrer el highway, así que llegan a la línea de golpe más lento bajo 100 % (cerca de una quinta parte menos al 75 %) y más rápido sobre 100 %. Activado, el tiempo en el highway cambia con la perspectiva para que lleguen a la velocidad de la consola: bajo 100 % cada nota se ve menos tiempo (en Experto 1,18 s en vez de 1,5 al 75 %; un highway más largo lo devuelve), sobre 100 % más tiempo. El Hyperspeed del juego funciona encima como siempre. Con dos o más jugadores, las perspectivas propias de sus highways hacen las notas algo más rápidas que en la consola (4-7 % al 75 %). Desactivado, los tiempos de la consola.",
          "Activado, como en la consola, cada nota que aciertas estalla en flamas y chispas sobre la línea de golpe. Desactivado, la nota simplemente desaparece y la línea de golpe queda más tranquila. El estallido azul del Star Power tiene su propio interruptor.",
          "Activado, como en la consola, mientras tu Star Power está activo cada acierto estalla en azul sobre la línea de golpe. Desactivado, los aciertos no muestran estallido durante el Star Power; el highway se sigue poniendo azul.",
          "Activado, como en la consola, saltan chispas de la línea de golpe mientras mantienes una nota larga. Desactivado, no se ven; la nota, sus puntos y el whammy no cambian.",
          "Activado, como en la consola, una nota abierta (o el bombo en la batería) lanza una onda de luz sobre la línea de golpe. Desactivado, la onda no se dibuja.",
          "Como en Clone Hero y YARG: si mantienes el traste de una nota hammer-on, pull-off o tap antes de que llegue a la línea de golpe, cuenta en cuanto entra en la ventana de acierto, sin volver a presionarlo en el momento justo. Lo demás es del juego: un hammer-on sigue necesitando la nota anterior acertada, una nota rasgueada su rasgueo, y una nota fallada o un rasgueo sin nota lo borra, así que después de fallar vuelves a presionar. Desactivado, como en la consola, el traste se presiona mientras la nota está dentro de la ventana.",
      },
      .choices = {
          "Escala del highway", "El tamaño del highway de notas cuando tocas solo.",
          "Largo del highway", "Las notas se ven antes, desde más lejos.",
          "Perspectiva del highway", "Qué tan inclinado se ve el highway: más plano o más empinado.",
          "Estilo del highway", "El aspecto del highway detrás de las notas.",
          "Opacidad del highway", "Cuánto del escenario se ve a través del highway.",
          "Volumen del instrumento al fallar", "Qué tan fuerte queda tu parte cuando fallas una nota.",
          "Tolerancia al soltar notas largas", "Cuánto perdona una nota larga que sueltes su traste.",
      },
      .choice_help = {
          "Hace el highway de notas más pequeño o más grande cuando tocas solo, anclado en la línea de golpe: las notas, los bordes, el multiplicador y el medidor de Star Power con él. Al 80 % se ve más del escenario alrededor. 100 % es el tamaño de la consola; con dos o más jugadores se quedan los tamaños del juego.",
          "Muestra cada nota así de antes, como en Clone Hero: el highway de la consola continúa más allá de su extremo lejano en su propia perspectiva, así que se hace un poco más alto y las notas de más vienen desde más lejos, mientras cada nota llega a la línea de golpe a la misma velocidad. En Experto una nota aparece normalmente 1,5 s antes de tocarla; al 150 %, 2,25 s. El momento para acertar las notas no cambia. Vale para todos los jugadores. Con una perspectiva más plana, la parte de más ocupa más pantalla. 100 % es el highway de la consola.",
          "La perspectiva del highway, como si la cámara mirara desde más arriba (bajo 100 %: el extremo lejano más ancho y sus notas más grandes, se lee más del highway) o desde más abajo (sobre 100 %: el extremo lejano más angosto y más comprimido). Las notas tardan lo mismo en recorrer el highway, así que bajo 100 % se mueven más lento cerca de la línea de golpe (cerca de una quinta parte menos al 75 %) y sobre 100 % más rápido: el interruptor de abajo mantiene la velocidad de la consola, o el Hyperspeed del juego lo compensa. El largo de arriba continúa la misma perspectiva. 100 % es la de la consola.",
          "Oscuro es el highway negro de la comunidad: la imagen del highway se vuelve negra, así las notas, las notas largas y las líneas resaltan.",
          "Bajo 100 % el escenario se ve a través del highway de notas: las notas, las líneas y los bordes siguen opacos. 100 % es el highway opaco de la consola.",
          "Cuando fallas una nota o rasgueas sin nota, el juego silencia la pista de tu instrumento hasta que aciertes otra. Aquí eliges cuánto queda: 0 % la silencia como en la consola, 50 % la deja a la mitad, 100 % la deja como estaba. Guitarra y bajo; con dos jugadores en la misma parte (comparten su pista) solo 100 % la cambia. La batería no cambia.",
          "Como en Clone Hero: cuando sueltas el traste de una nota larga, la nota sigue este tiempo como si la mantuvieras. Si la sueltas un momento antes para llegar a la siguiente nota, o levantas un dedo un instante, la nota larga no se corta; si vuelves a presionar el traste dentro de ese tiempo, sigue; si la nota termina dentro de ese tiempo, cuenta como mantenida hasta el final. Mientras perdona, la nota sigue sumando puntos como si la mantuvieras (como mucho este tiempo cada vez). Desactivada, como en la consola, una nota larga termina en el momento en que la sueltas.",
      },
      .choice_values = {{{}, {}, {}, {"Original", "Oscuro"}, {}, {"Silenciado"}, {"Desactivada"}}},
      .done_title = "¡El escenario es tuyo!",
      .done_text = "El juego se instaló correctamente. Puedes salir a tocar ya o revisar primero los ajustes de video, "
                   "gráficos y tus instrumentos; siempre podrás cambiarlos desde el launcher.",
      .dlc_where = "El juego muestra las canciones en Partida rápida: en el repertorio, el botón azul (Descarga de "
                   "contenido).",
      .extracting_title = "Afinando el escenario",
      .extracting_text = "Estamos extrayendo el juego. Puede tardar unos minutos; no cierres el launcher.",
      .keyboard_tap_title = "Activar rasgueo al presionar botón",
      .keyboard_tap_hint = "Cada tecla de traste rasguea al presionarla; los trastes que presiones con menos de 20 ms de diferencia cuentan como un acorde: un solo rasgueo.",
      .part_instrument = "Guitarra",
      .part_vocals = "Voz",
  };
  static const GameTexts kItalian{
      .welcome_title = "Benvenuto nel backstage",
      .welcome_text = "Prima di salire sul palco bisogna installare il gioco. Il launcher estrae i file dalla tua ISO "
                      "Xbox 360; dovrai farlo una sola volta.",
      .toggles = {
          "Bloom", "Il bagliore attorno alle luci e alle superfici chiare.",
          "Profondità di campo", "Lo sfondo sfocato dietro ciò che è a fuoco.",
          "Correzione del colore", "L'aspetto di ogni locale; disattivata spegne anche la grana.",
          "Grana", "La grana sull'immagine. Richiede la correzione del colore.",
          "Vignettatura", "Angoli più scuri, dove un locale la attiva.",
          "Macchie d'inchiostro", "L'effetto d'inchiostro che una canzone aggiunge all'immagine.",
          "Salta i video introduttivi", "Il gioco parte dalla schermata del titolo, senza i loghi né l'intro.",
          "Menu di debug del gioco", "Il menu di debug di Neversoft nel menu principale e nel menu di pausa.",
          "Effetto sonoro della leva whammy", "La leva whammy piega l'intonazione delle note lunghe.",
          "Abbassa la traccia sugli errori", "La tua parte più bassa dopo un errore, come sulla console.",
          "Note alla velocità della console", "Le note arrivano alla linea di battuta veloci come al 100 %.",
          "Esplosione al colpo", "Fiamme e scintille sulla linea di battuta quando colpisci una nota.",
          "Esplosione dello Star Power", "L'esplosione blu a ogni colpo mentre lo Star Power è attivo.",
          "Scintille delle note lunghe", "Le scintille sulla linea di battuta mentre tieni una nota lunga.",
          "Onda delle note aperte e della cassa", "L'onda sull'autostrada a una nota aperta o alla cassa.",
          "Front-end infinito", "HOPO e tap premuti in anticipo contano quando entrano nella finestra.",
      },
      .toggle_help = {
          "L'alone di luce attorno alle luci del palco, alla pirotecnica e alle superfici più luminose. Disattivato, l'immagine è più nitida e piatta.",
          "Sfoca lo sfondo in alcune inquadrature e dietro i menu e il menu di pausa, come l'obiettivo di una telecamera. Disattivata, tutto resta nitido.",
          "La luminosità, il contrasto e la saturazione di ogni locale, le dissolvenze al nero e l'immagine grigia mentre l'indicatore rock è nel rosso. Disattivata, si vedono i colori propri della scena e la grana si spegne con essa: senza questo passaggio è molto più forte.",
          "Una grana fine e in movimento sull'immagine, come su pellicola. Si vede solo con la correzione del colore attiva.",
          "Scurisce gli angoli dell'immagine nei locali e nei momenti che la usano.",
          "Le macchie d'inchiostro nero che il gioco dipinge sull'immagine durante una canzone.",
          "Salta a ogni avvio i loghi di Activision, RedOctane e Neversoft e il video introduttivo del gioco, e l'attesa dell'avviso legale una volta caricato il gioco: il gioco si apre sulla schermata del titolo.",
          "Aggiunge la voce Debug Menu al menu principale e al menu di pausa: il menu degli sviluppatori del gioco (Unlock All, Skip Into Song, il bot, il tempo della canzone, il locale, gli FPS, ...). I suoi testi sono in inglese, alcune voci non fanno nulla senza gli strumenti degli sviluppatori, e Unlock All e le voci dei soldi cambiano il tuo salvataggio come giocare.",
          "Attivato, come sulla console, muovere la leva whammy su una nota lunga piega l'intonazione del tuo strumento. Disattivato, la nota mantiene la sua intonazione; la leva fa ancora ondeggiare la nota sulla pista e riempie ancora lo Star Power sulle note Star Power.",
          "Attivato, come sulla console, una nota sbagliata o una pennata senza nota abbassano la traccia del tuo strumento finché non colpisci di nuovo una nota; il volume sotto dice quanto ne resta (0 % la silenzia). Disattivato, la tua traccia non cambia mai.",
          "Con una prospettiva diversa dal 100 % le note impiegano lo stesso tempo a percorrere la pista, quindi arrivano alla linea di battuta più lente sotto il 100 % (circa un quinto in meno al 75 %) e più veloci sopra. Attivato, il tempo sulla pista cambia con la prospettiva perché vi arrivino alla velocità della console: sotto il 100 % ogni nota resta visibile meno a lungo (in Esperto 1,18 s invece di 1,5 al 75 %; una pista più lunga lo restituisce), sopra il 100 % più a lungo. L'Hyperspeed del gioco si aggiunge come sempre. Con due o più giocatori le prospettive proprie delle loro piste rendono le note un po' più veloci che sulla console (4-7 % al 75 %). Disattivato, i tempi della console.",
          "Attivato, come sulla console, ogni nota colpita esplode in fiamme e scintille sulla linea di battuta. Disattivato, la nota scompare e basta, e la linea di battuta resta più tranquilla. L'esplosione blu dello Star Power ha il suo interruttore.",
          "Attivato, come sulla console, mentre il tuo Star Power è attivo ogni colpo esplode in blu sulla linea di battuta. Disattivato, durante lo Star Power i colpi non mostrano esplosioni; l'autostrada diventa comunque blu.",
          "Attivato, come sulla console, dalla linea di battuta escono scintille finché tieni una nota lunga. Disattivato, non si vedono; la nota, i suoi punti e la leva whammy non cambiano.",
          "Attivato, come sulla console, una nota aperta (o la cassa alla batteria) manda un'onda di luce sulla linea di battuta. Disattivato, l'onda non viene disegnata.",
          "Come in Clone Hero e YARG: se tieni il tasto di una nota hammer-on, pull-off o tap prima che arrivi alla linea di battuta, conta appena entra nella finestra di colpo, senza premerlo di nuovo al momento giusto. Il resto è del gioco: un hammer-on richiede sempre la nota prima colpita, una nota pennata la sua pennata, e una nota mancata o una pennata senza nota lo cancella, quindi dopo un errore premi di nuovo. Disattivato, come sulla console, il tasto va premuto mentre la nota è nella finestra.",
      },
      .choices = {
          "Dimensione della pista", "La dimensione della pista delle note quando suoni da solo.",
          "Lunghezza della pista", "Le note viste prima, da più lontano.",
          "Prospettiva della pista", "Quanto è inclinata la pista: più piatta o più ripida.",
          "Stile della pista", "L'aspetto della pista dietro le note.",
          "Opacità della pista", "Quanto del locale si vede attraverso la pista.",
          "Volume dello strumento sugli errori", "Quanto resta forte la tua parte quando sbagli una nota.",
          "Tolleranza al rilascio delle note lunghe", "Quanto una nota lunga perdona che lasci il suo tasto.",
      },
      .choice_help = {
          "Rende la pista delle note più piccola o più grande quando suoni da solo, ancorata alla linea di battuta: le note, i bordi, il moltiplicatore e l'indicatore di Star Power con essa. All'80 % si vede più palco intorno. 100 % è la dimensione della console; con due o più giocatori restano le dimensioni del gioco.",
          "Mostra ogni nota altrettanto prima, come in Clone Hero: la pista della console prosegue oltre la sua estremità lontana nella sua stessa prospettiva, quindi diventa un po' più alta e le note in più arrivano da più lontano, mentre ogni nota arriva alla linea di battuta alla stessa velocità. In Esperto una nota appare normalmente 1,5 s prima di suonarla; al 150 %, 2,25 s. Il tempo per colpire le note non cambia. Vale per tutti i giocatori. Con una prospettiva più piatta la parte in più occupa più schermo. 100 % è la pista della console.",
          "La prospettiva della pista, come se la telecamera guardasse da più in alto (sotto il 100 %: l'estremità lontana più larga e le sue note più grandi, si legge più pista) o da più in basso (sopra il 100 %: l'estremità lontana più stretta e più compressa). Le note impiegano lo stesso tempo a percorrere la pista, quindi sotto il 100 % si muovono più lente vicino alla linea di battuta (circa un quinto in meno al 75 %) e sopra il 100 % più veloci: l'interruttore sotto mantiene la velocità della console, oppure l'Hyperspeed del gioco lo compensa. La lunghezza sopra prosegue la stessa prospettiva. 100 % è quella della console.",
          "Scuro è la pista nera della community: l'immagine della pista diventa nera, così le note, le note lunghe e le linee risaltano.",
          "Sotto il 100 % il locale si vede attraverso la pista delle note: le note, le linee e i bordi restano opachi. 100 % è la pista opaca della console.",
          "Quando sbagli una nota o fai una pennata senza nota, il gioco silenzia la traccia del tuo strumento finché non colpisci di nuovo una nota. Qui scegli quanto ne resta: 0 % la silenzia come sulla console, 50 % la dimezza, 100 % la lascia com'era. Chitarra e basso; con due giocatori sulla stessa parte (ne condividono la traccia) cambia solo con 100 %. La batteria non cambia.",
          "Come in Clone Hero: quando lasci il tasto di una nota lunga, la nota continua per questo tempo come se la tenessi ancora. Se la lasci un attimo prima per raggiungere la nota successiva, o sollevi un dito per un istante, la nota lunga non si interrompe; se premi di nuovo il tasto entro questo tempo, continua; se la nota finisce entro questo tempo, conta come tenuta fino alla fine. Mentre perdona, la nota continua a dare punti come se la tenessi (al massimo questo tempo ogni volta). Disattivata, come sulla console, una nota lunga finisce nel momento in cui la lasci.",
      },
      .choice_values = {{{}, {}, {}, {"Originale", "Scuro"}, {}, {"Muto"}, {"Disattivata"}}},
      .done_title = "Il palco è tuo!",
      .done_text = "Il gioco è stato installato. Vai a suonare subito o controlla prima le impostazioni video, grafiche e "
                   "dei tuoi strumenti; potrai sempre cambiarle nel launcher.",
      .dlc_where = "Il gioco mostra i brani in Partita veloce: nella scaletta, con il tasto blu.",
      .extracting_title = "Accordiamo il palco",
      .extracting_text = "Stiamo estraendo il gioco. Può richiedere qualche minuto; non chiudere il launcher.",
      .keyboard_tap_title = "Plettrata alla pressione di un tasto",
      .keyboard_tap_hint = "Ogni tasto della chitarra plettra quando lo premi; i tasti premuti a meno di 20 ms l'uno dall'altro sono un accordo, una sola plettrata.",
      .part_instrument = "Chitarra",
      .part_vocals = "Voce",
  };
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}


namespace {

// The frets' colors (the mockup's) and the chips' text colors.
constexpr uint32_t kGreen = 0x3FAE5F;
constexpr uint32_t kRed = 0xD9443A;
constexpr uint32_t kYellow = 0xE8C547;
constexpr uint32_t kBlue = 0x3E82D6;
constexpr uint32_t kOrange = 0xEB8A35;
constexpr uint32_t kGrey = 0x2A2A30;
constexpr uint32_t kOnFret = 0x0E0E10;
constexpr uint32_t kOnGrey = 0xC9C9D0;
constexpr uint32_t kOnStarPower = 0xC5DC3A;

// One language's words for the guitar's functions.
struct ControlWords {
  const char* frets;
  const char* strum_group;
  const char* menus;
  const char* green;
  const char* red;
  const char* yellow;
  const char* blue;
  const char* orange;
  const char* strum_up;
  const char* strum_down;
  const char* whammy;
  const char* whammy_chip;
  const char* dpad_up;
  const char* dpad_down;
  const char* right_stick;
};

// The game's guitar on the Xbox 360 controller (what the game reads from a guitar, and from a controller or the
// keyboard reported as one, src/startup.cpp's gamepad_subtype): the frets on A, B, Y, X and LB, strumming on the
// D-pad, the whammy bar on the right stick, Star Power on Back. Back is Star Power in the menus too, so it is listed
// once.
std::vector<GameControlGroup> Guitar(const ControlWords& w) {
  return {
      {w.frets,
       {
           {int(Bind::kA), "", kGreen, kOnFret, w.green},
           {int(Bind::kB), "", kRed, kOnFret, w.red},
           {int(Bind::kY), "", kYellow, kOnFret, w.yellow},
           {int(Bind::kX), "", kBlue, kOnFret, w.blue},
           {int(Bind::kLeftShoulder), "", kOrange, kOnFret, w.orange},
       }},
      {w.strum_group,
       {
           {int(Bind::kDpadUp), "\xE2\x86\x91", kGrey, kOnGrey, w.strum_up, w.dpad_up},
           {int(Bind::kDpadDown), "\xE2\x86\x93", kGrey, kOnGrey, w.strum_down, w.dpad_down},
           {int(Bind::kRStickRight), w.whammy_chip, kGrey, kOnGrey, w.whammy, w.right_stick},
           {int(Bind::kBack), "SP", kGrey, kOnStarPower, "Star Power"},
       }},
      {w.menus,
       {
           {int(Bind::kStart), "START", kGrey, kOnGrey, "Start"},
       }},
  };
}

// One language's words for the drums' functions.
struct DrumWords {
  const char* pads;
  const char* kick_group;
  const char* menus;
  const char* red;
  const char* yellow_cymbal;
  const char* yellow_pad;
  const char* blue;
  const char* orange;
  const char* green;
  const char* kick;
  const char* kick_chip;
  const char* dpad_up;
  const char* dpad_down;
};

// The game's drums on the Xbox 360 controller, in the highway's order: a Guitar Hero kit's pads on B, Y, X and A, its
// orange cymbal on RB and its kick pedal on LB; a Rock Band kit (four lanes) has no orange. Star Power on Back; the
// menus on the D-pad and Start.
std::vector<GameControlGroup> Drums(const DrumWords& w, bool four) {
  std::vector<GameControl> pads = {
      {int(Bind::kB), "", kRed, kOnFret, w.red},
      {int(Bind::kY), "", kYellow, kOnFret, four ? w.yellow_pad : w.yellow_cymbal},
      {int(Bind::kX), "", kBlue, kOnFret, w.blue},
  };
  if (!four) pads.push_back({int(Bind::kRightShoulder), "", kOrange, kOnFret, w.orange});
  pads.push_back({int(Bind::kA), "", kGreen, kOnFret, w.green});
  return {
      {w.pads, pads},
      {w.kick_group,
       {
           {int(Bind::kLeftShoulder), w.kick_chip, kGrey, kOnGrey, w.kick},
           {int(Bind::kBack), "SP", kGrey, kOnStarPower, "Star Power"},
       }},
      {w.menus,
       {
           {int(Bind::kDpadUp), "\xE2\x86\x91", kGrey, kOnGrey, w.dpad_up, w.dpad_up},
           {int(Bind::kDpadDown), "\xE2\x86\x93", kGrey, kOnGrey, w.dpad_down, w.dpad_down},
           {int(Bind::kStart), "START", kGrey, kOnGrey, "Start"},
       }},
  };
}

}  // namespace

const std::vector<GameControlGroup>& GameDrumControlsFor(uint32_t language, bool four_lanes) {
  static const DrumWords kEnglish{"Drums \xC2\xB7 Pads", "Drums \xC2\xB7 Kick and Star Power", "Menus", "Red pad",
                                  "Yellow cymbal", "Yellow pad", "Blue pad", "Orange cymbal", "Green pad",
                                  "Kick pedal", "KICK", "D-pad up", "D-pad down"};
  static const DrumWords kGerman{"Schlagzeug \xC2\xB7 Pads", "Schlagzeug \xC2\xB7 Bass und Star Power", "Menüs",
                                 "Rotes Pad", "Gelbes Becken", "Gelbes Pad", "Blaues Pad", "Oranges Becken",
                                 "Grünes Pad", "Bassdrum-Pedal", "BASS", "Steuerkreuz hoch", "Steuerkreuz runter"};
  static const DrumWords kFrench{"Batterie \xC2\xB7 Pads", "Batterie \xC2\xB7 Grosse caisse et Star Power", "Menus",
                                 "Pad rouge", "Cymbale jaune", "Pad jaune", "Pad bleu", "Cymbale orange", "Pad vert",
                                 "Pédale de grosse caisse", "GC", "Croix haut", "Croix bas"};
  static const DrumWords kSpanish{"Batería \xC2\xB7 Pads", "Batería \xC2\xB7 Bombo y Star Power", "Menús",
                                  "Pad rojo", "Platillo amarillo", "Pad amarillo", "Pad azul", "Platillo naranja",
                                  "Pad verde", "Pedal del bombo", "BOMBO", "Cruceta arriba", "Cruceta abajo"};
  static const DrumWords kItalian{"Batteria \xC2\xB7 Pad", "Batteria \xC2\xB7 Cassa e Star Power", "Menu",
                                  "Pad rosso", "Piatto giallo", "Pad giallo", "Pad blu", "Piatto arancione",
                                  "Pad verde", "Pedale della cassa", "CASSA", "Croce su", "Croce giù"};
  const DrumWords& words = language == 3   ? kGerman
                           : language == 4 ? kFrench
                           : language == 5 ? kSpanish
                           : language == 6 ? kItalian
                                           : kEnglish;
  // Built once per language and kind of kit.
  static std::vector<GameControlGroup> built[7][2];
  static bool done[7][2] = {};
  const uint32_t index = language < 7 ? language : 1;
  if (!done[index][four_lanes]) {
    built[index][four_lanes] = Drums(words, four_lanes);
    done[index][four_lanes] = true;
  }
  return built[index][four_lanes];
}

const std::vector<GameControlGroup>& GameControlsFor(uint32_t language) {
  static const std::vector<GameControlGroup> kEnglish = Guitar({
      "Guitar \xC2\xB7 Frets", "Guitar \xC2\xB7 Strum and effects", "Menus", "Green fret", "Red fret", "Yellow fret",
      "Blue fret", "Orange fret", "Strum up", "Strum down", "Whammy bar", "WHAM", "D-pad up", "D-pad down",
      "Right stick"});
  static const std::vector<GameControlGroup> kGerman = Guitar({
      "Gitarre \xC2\xB7 Bünde", "Gitarre \xC2\xB7 Anschlag und Effekte", "Menüs", "Grüner Bund", "Roter Bund",
      "Gelber Bund", "Blauer Bund", "Oranger Bund", "Anschlag hoch", "Anschlag runter", "Whammy-Hebel", "WHAM",
      "Steuerkreuz hoch", "Steuerkreuz runter", "Rechter Stick"});
  static const std::vector<GameControlGroup> kFrench = Guitar({
      "Guitare \xC2\xB7 Frettes", "Guitare \xC2\xB7 Grattage et effets", "Menus", "Frette verte", "Frette rouge",
      "Frette jaune", "Frette bleue", "Frette orange", "Grattage haut", "Grattage bas", "Levier de vibrato", "VIBR",
      "Croix haut", "Croix bas", "Stick droit"});
  static const std::vector<GameControlGroup> kSpanish = Guitar({
      "Guitarra \xC2\xB7 Trastes", "Guitarra \xC2\xB7 Rasgueo y efectos", "Menús", "Traste verde", "Traste rojo",
      "Traste amarillo", "Traste azul", "Traste naranja", "Rasgueo arriba", "Rasgueo abajo", "Palanca de trémolo",
      "TRÉM", "Cruceta arriba", "Cruceta abajo", "Stick derecho"});
  static const std::vector<GameControlGroup> kItalian = Guitar({
      "Chitarra \xC2\xB7 Tasti", "Chitarra \xC2\xB7 Plettro ed effetti", "Menu", "Tasto verde", "Tasto rosso",
      "Tasto giallo", "Tasto blu", "Tasto arancione", "Plettrata su", "Plettrata giù", "Leva del vibrato", "VIBR",
      "Croce su", "Croce giù", "Levetta destra"});
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}

}  // namespace launcher::game
