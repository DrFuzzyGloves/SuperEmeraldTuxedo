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

## Adapter design

1. Detect Super Emerald before the generic expansion profile. Recognize
   sections 0–4 by `0x08012025` and PC sections 5–13 by `0x08015025`.
   Select a complete, checksum-valid generation from one 14-sector slot.
   The same save may contain a legacy generation in the other slot.
2. Feed the unpacked records to the existing expansion codec. The packed
   PC has 35,651 bytes, including names, wallpapers and fusion data. Box
   records are 78 bytes on disk and expand to 80 bytes by restoring the
   checksum at offset 28. The encrypted data starts at offset 32 after
   expansion. Party records are 100 bytes and keep their original codec.
   In the current build, SaveBlock1 stores the party count at byte 564
   and the party at byte 568. Use the ROM's ID tables for species, forms,
   moves, items and abilities.
3. For a Bank deposit or return, repack the target record, write only the
   affected sectors in the selected slot, and recompute their checksums.
   Preserve the backup generation and the SaveBlock3 chunks that follow
   each sector's data. Start by validating read-only recognition before
   enabling edits or transfers.

A disposable mGBA save with two valid generations was used to swap the
first and last records of Box 15. Only the active PC sector and its
checksum changed. The game reopened the edited save with the Alolan
Vulpix's held item and the Lapras's shiny status intact. This verifies
the save-format operation outside PKForge.
