# PKForge compatibility

Super Emerald is based on pokeemerald-expansion 1.18.0. The regular PC
holds 15 boxes of 30 Pokémon. The current save is 128 KiB and includes
two rotating save slots. The game reads older 14-box storage as well.

The current PC format needs a dedicated profile. The storage sectors use
signature `0x08015025`. The legacy signature is `0x08012025`.
Each packed box record omits the Pokémon's two-byte checksum at
`BoxPokemon.checksum`. The game reconstructs that field after a successful
read. Each sector has a 3,968-byte data area. The checksum covers the used bytes
in that sector according to the packed or legacy layout.
The buffer contains the active box index, packed records, names, wallpapers
and fusion data. Sector stride, rotation, footer fields and the SaveBlock3
chunks are defined in [save.h](../../include/save.h). The transfer and legacy
paths are in [save.c](../../src/save.c). Species, forms, moves, items and
abilities use this project's constants.

PKForge's generic adapter selects sections with the legacy signature and
expects full-sized Pokémon records. It cannot locate the packed PC sectors.

A profile should round-trip a disposable save before enabling writes.
Test the first and last Box 15 slots, a shiny Pokémon, a regional
form, a held item and a nicknamed Pokémon. Reopen the returned save in
the game and verify that the party, other boxes and progress are intact.
Use [PKForge's developer reference](https://pkforgeapp.com/wiki/for-rom-hack-developers/)
for the profile requirements and the [support list](https://pkforgeapp.com/wiki/rom-hacks/)
for released compatibility.
