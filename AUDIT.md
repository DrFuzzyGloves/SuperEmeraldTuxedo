# Super Emerald audit coverage

No test proves a game free of bugs. This file is the audit's working record:
the method, what each pass covered, how each finding was proven fixed, and the
next concrete case to test. Start every pass from the latest `master` and read
"Next case" at the end of the newest pass before doing anything else.

## Method (repeatable)

### 1. Baseline

Record at the start of a pass: the starting commit, whether `make` and
`make check-se` pass, the latest public BPS and the reports still open.

### 2. Severity

| Level | Meaning | Examples |
|---|---|---|
| S1 | Freeze, crash, save corruption, progress blocker | soft lock, script that never ends, save data overwritten, door that is the only way forward |
| S2 | Reward or content lost, map unreachable, wrong battle or menu | gift that can be missed for good, warp into the void, Pokénav hint that sends the player nowhere |
| S3 | Wrong but playable | a character that ignores progress, an NPC that stays frozen |
| S4 | Visual or text | sprite under a pier, wrong colour, wording |

Work in that order. S4 is fixed early only when it hides something the player
needs (for example, the player sprite disappearing).

### 3. Static coverage (whole game, every pass)

All of these read the game's own data and cost no emulator time.

| Command | Covers |
|---|---|
| `make check-se` | `tools/sfr/se/check_project.py`: warps, connections, graphics, flags/vars, trainers, bag-space for key items, gifts to the PC, rails, step-on warps and, since this pass, walkable black cells |
| `python3 tools/sfr/npc_audit.py` | NPCs left over from imported maps |
| `python3 tools/sfr/se/audit_scripts.py [--all]` | Walks every object, sign and trigger script through goto/call/branches/switch: scripts that end locked, switches with no case for a stored value, flags tested but never set, values never stored, gifts marked as given before checking the Bag |
| `python3 tools/sfr/se/audit_void.py [--fix]` | Cells reachable from a warp that draw nothing (the player walks into the void). Also part of `make check-se` |
| `python3 tools/sfr/se/audit_cover.py` | Reachable cells whose top metatile layer is opaque, so the player vanishes under them. Prints candidates: roofs and bridges you walk under are correct and stay; floors, piers and steps are fixed with `tools/sfr/se/fix_cover_layers.py` |
| `make check TESTS="SE"`, `make check` | Battle and engine tests, including the regression tests named below |

A static finding is a candidate. It is confirmed in the source or in mGBA
before it is fixed, and the confirmation goes in the pass log.

### 4. Emulator coverage

Every emulator check is recorded with one of three labels, never mixed:

- **played**: reached in mGBA with normal controls from a real save;
- **prepared**: started from a save placed with the warp hook and flags/vars
  set by hand (test ROM only, never committed);
- **source**: read in code or data only.

Key saves are kept per milestone so a scene can be repeated without replaying
the game: start of Hoenn (`f9.sav`, Route 102), Vermilion before the Rainbow
Pass (`old_verm.sav`), Sinnoh after the League (`new_valor.sav`), plus the
saves listed in each pass. Edge cases to try at every story event: lose the
battle, refuse the dialogue, leave and re-enter the map, save and reload, and
receive the reward with a full Bag.

### 5. Fix by cause

For each confirmed bug: steps, expected result, actual result, the change.
Run the same case before and after, plus one variant that already worked.
When a pattern is found once, search every use before fixing (the static
tools above exist for that). Add an automated test when the engine allows it.

### 6. Close the pass

`make`, `make check-se`, tests, commit and push. Record which changes need a
new public BPS and write the next concrete case.


## Continuity and progression review

Kanto, Johto and the Sevii Islands follow FireRed / LeafGreen and
HeartGold / SoulSilver. Sinnoh follows Diamond / Pearl / Platinum. The new
Rocket and Galactic cases build on those events. Sinnoh and Kanto can be
visited in either order after the Johto League.

| Area | Verification |
| --- | --- |
| All regions | Checked 1,579 map JSON records and cross-checked 4,525 warps in 1,569 linked maps against the build. The structural checker reports zero problems. This pass did not replay every map or menu from a fresh save. |
| Kanto and Sevii link rooms | Tested both warp destinations and dynamic returns for all 19 upstairs Pokémon Centers in the mGBA engine. The imported destination maps are excluded from this ROM. Link multiplayer was outside this check. |
| Regional sea travel | Tested ferry gates and destinations in mGBA from both sides of the progression requirements. |
| Sinnoh | Checked the post-DPP map flags and Route 210 café with and without the legacy Psyduck flag. Looker can give a lead before the League and start the case afterward. |
| Quest rewards and ending | Exercised progression, full Bag, recovery, and duplicate prevention for Giovanni's Master Ball, Looker's Oval Charm and Cyrus's Gold Bottle Cap in compiled scripts. Also exercised Norman's final dialogue gate. |
| Cinnabar mansion | Redesign remains pending the replacement maps. |

## Kanto · Silph Co.

Reviewed the map events, their scripts and the post-occupation state set on
arrival in Kanto. The old occupation branches remain in the source, but the
regional initializer hides those trainers and skips the old cutscenes.

| Map directory under `data/maps` | Manual source review | ROM playtest |
| --- | --- | --- |
| `SilphCo_1F_Frlg` | Reception, stairs and elevator access | Pending |
| `SilphCo_2F_Frlg` | Thunder Wave tutor, door and trainer visibility | Pending |
| `SilphCo_3F_Frlg` | Employee, hidden trainer and door state | Pending |
| `SilphCo_4F_Frlg` | Employee, doors and item pickups | Pending |
| `SilphCo_5F_Frlg` | Employee, reports, Card Key and item pickups | Pending |
| `SilphCo_6F_Frlg` | Employees, trainer visibility and door state | Pending |
| `SilphCo_7F_Frlg` | Lapras gift and repeat dialogue, employees and skipped rival scene | Pending |
| `SilphCo_8F_Frlg` | Employee, scientist and door state | Pending |
| `SilphCo_9F_Frlg` | Rest area, historical healing branch and doors | Pending |
| `SilphCo_10F_Frlg` | Employee, trainer visibility and door state | Pending |
| `SilphCo_11F_Frlg` | President and secretary, Master Ball, later Porygon2 gift and skipped occupation finale | Pending |
| `SilphCo_Elevator_Frlg` | Menu, cancellation and return destinations for all 11 floors | Pending |

## All-map source pass

The sweep read 1,578 map files and inventoried 9,216 object events, 4,557
warps, 2,682 background events and 588 coordinate events. It checked that
direct named event scripts exist and searched all per-map scripts for premature
gift completion and inherited dialogue that credits the visitor with old events.
This coverage records source checks, with manual follow-up on the findings.

| Map directory | Finding reviewed | ROM playtest |
| --- | --- | --- |
| `CeladonCity_Condominiums_1F_Frlg` | Tea delivery in the legacy branch | Pending |
| `CeruleanCity_House5_Frlg` | Powder Jar delivery | Pending |
| `VermilionCity_PokemonCenter_1F_Frlg` | VS Seeker delivery | Pending |
| `DarkCave_NorthSide_hns` | BlackGlasses delivery | Pending |
| `FloaromaTown_House1_sinnoh` | Aerial Ace TM delivery | Pending |
| `HearthomeCity_Flat2_F2_sinnoh` | Shell Bell delivery | Pending |
| `HearthomeCity_PoffinHouse_sinnoh` | Pokéblock Case delivery | Pending |
| `PokemonMansion_MaidsRoom_sinnoh` | Soothe Bell delivery | Pending |
| `Route201_sinnoh` | Potion delivery | Pending |
| `MtCoronet_1F_TunnelRoom_sinnoh` | Visible Galactic trainers acknowledge the team's defeat | Pending |

The Route 116 Repeat Ball event was checked and already has a retry path.
Two Island's rescue dialogue belongs to a cutscene skipped by Kanto's
post-story initializer. Individual narrative review and ROM coverage are
still open outside the maps and cases recorded above.

## Dialogue continuity pass

Searched the text in all 1,528 per-map script files for references to the
visitor's identity, family and participation in earlier events. Checked the
state and event bindings of the flagged candidates before altering them.
This is a text sweep with targeted manual review, not individual certification
of every dialogue branch.

- Olivine Gym: Jasmine acknowledges the Johto League victory after her badge
  and gift checks. The Silver Wing can still be claimed if the bag was full.
- Mahogany hideout and the Rocket officer: the next lead is Proton's supplies
  on Five Island, with directions to Bill and the Vermilion ferry.
- Eterna Galactic Building: a grunt mentions the message from their old boss
  before Travis confirms who sent it.
- Mt. Coronet tunnel: the non-battling former grunt now appears as a hiker.
- Celadon condominiums, Three Island tunnel and Sevault Canyon: reachable
  conversations no longer assume earlier meetings, gifts or a Kanto hometown.
- Floaroma Meadow and Two Island: checked the original rescue dialogue against
  the imported storyline's flags. Their original scenes remain skipped.

## Door, movement and exterior lighting pass

- Veilstone Department Store: the exterior warp at (25, 30) uses metatile
  0x25C. Its animation now covers the 16×16 glass tile below the façade.
  The three sliding frames use the same palette as the closed door.
- Canalave arrival: the passenger spawns one tile north of Dawn. Both face
  each other directly before the welcome message.
- The source sweep resolved the labels referenced by 3,172 movement calls.
  This checks references, with manual follow-up on the Canalave arrival.
- Reviewed the palette sources and lighting flags for all 279 map headers
  classified as naturally lit exteriors and counted 40 light sprite events.
  One remaining loose sidecar belongs to the Goldenrod store roof. The roof
  shares the Department Store palettes and does not load that sidecar.
- Rechecked inherited dialogue about Pokétch features, correcting visible
  conversations in Canalave, Jubilife, Solaceon and the Resort Area.
- ROM playtesting remains pending for movement trajectories, door transitions,
  time changes and the appearance of each exterior.

## Transit maps with no local narrative events

Reviewed the listed rooms individually for local dialogue and event bindings. Each has an empty map script, no NPCs, coordinate or background events, and no shared event or script map. Each listed warp leads to a destination warp that points back. This is source coverage only; collision and in-ROM traversal remain untested.

- `BattlePark_Access`
- `DragonsDen_Entrance_hns`
- `EternaCity_GalacticBuilding_B1F_sinnoh`
- `Gate_Route40_hns`
- `IronIsland_1F_sinnoh`
- `JubilifeCity_Flat1_F3_sinnoh`
- `MagmaHideout_2F_3R`
- `MeteorFalls_StevensCave`
- `MtEmber_SummitPath_1F_Frlg`
- `MtEmber_SummitPath_3F_Frlg`
- `NavelRock_1F_Frlg`
- `NavelRock_B1F`
- `NavelRock_B1F_Frlg`
- `NavelRock_BasePath_B10F_Frlg`
- `NavelRock_BasePath_B11F_Frlg`
- `NavelRock_BasePath_B1F_Frlg`
- `NavelRock_BasePath_B2F_Frlg`
- `NavelRock_BasePath_B3F_Frlg`
- `NavelRock_BasePath_B4F_Frlg`
- `NavelRock_BasePath_B5F_Frlg`
- `NavelRock_BasePath_B6F_Frlg`
- `NavelRock_BasePath_B7F_Frlg`
- `NavelRock_BasePath_B8F_Frlg`
- `NavelRock_BasePath_B9F_Frlg`
- `NavelRock_Down01`
- `NavelRock_Down02`
- `NavelRock_Down03`
- `NavelRock_Down04`
- `NavelRock_Down05`
- `NavelRock_Down06`
- `NavelRock_Down07`
- `NavelRock_Down08`
- `NavelRock_Down09`
- `NavelRock_Down10`
- `NavelRock_Down11`
- `NavelRock_Entrance`
- `NavelRock_Fork`
- `NavelRock_Fork_Frlg`
- `NavelRock_SummitPath_2F_Frlg`
- `NavelRock_SummitPath_3F_Frlg`
- `NavelRock_SummitPath_4F_Frlg`
- `NavelRock_SummitPath_5F_Frlg`
- `NavelRock_Up1`
- `NavelRock_Up2`
- `NavelRock_Up3`
- `NavelRock_Up4`
- `Route226_Access_sinnoh`
- `SandgemTown_RivalHouse_F2_sinnoh`
- `SeafloorCavern_Room7`
- `SinnohVictoryRoad_1F_Room1_sinnoh`
- `SinnohVictoryRoad_1F_Room3_sinnoh`
- `SolaceonRuins_Room1_Southeast_sinnoh`
- `SolaceonRuins_Room2_Northeast_sinnoh`
- `SolaceonRuins_Room2_Southeast_sinnoh`
- `SolaceonRuins_Room3_Northwest_sinnoh`
- `SolaceonRuins_Room4_sinnoh`
- `SolaceonRuins_Room4_Southeast_sinnoh`
- `SolaceonRuins_Room5_sinnoh`
- `SolaceonRuins_Room5_Southwest_sinnoh`
- `SolaceonRuins_Room6_Northwest_sinnoh`
- `SolaceonRuins_Room6_sinnoh`
- `SolaceonRuins_Room6_Southeast_sinnoh`
- `VeilstoneCity_DepartmentStore_Roof_sinnoh`

## Sinnoh Ribbon Syndicate

- `ResortArea_RibbonSyndicate_F1_sinnoh`: Read all five NPC scripts and checked the exterior and upstairs warp destinations. Corrected the six-tile offset in both axes for all five NPCs and three warps. Both exit tiles and the stair now coincide with the drawn doorway and stair.
- `ResortArea_RibbonSyndicate_F2_sinnoh`: Read all four NPC scripts, including the spa acceptance, refusal and repeat branches. Checked the return warp to the corrected first-floor stair. Both floors still need a ROM playtest.

## S.S. Aqua

Read the dialogue and event bindings of all eleven Aqua interiors together with the Johto initialization and cruise scripts. ROM traversal and trainer sight lines remain untested.

- `SSAqua_1F_hns`: boarding, crew, exit sailor, cabin destinations and departure announcement. The idle sailor now describes the route without announcing a departure.
- `SSAqua_B1F_hns`: passenger battles, crew and both stairs. The on-duty sailor no longer sends the player looking for a hidden crewmate.
- `SSAqua_CaptainsRoom_hns` and `SSAqua_RoomSSE_hns`: the captain and grandfather now have dialogue consistent with the skipped missing-child event.
- `SSAqua_PlayersRoom_hns`: bed, healing, arrival while sailing and corridor return.
- `SSAqua_RoomNW_hns`: restored Edward and Corey to walkable floor tiles inside the cabin. Checked their battles and the hidden sailor.
- `SSAqua_RoomNE_hns`, `SSAqua_RoomNNE_hns`, `SSAqua_RoomSE_hns`, `SSAqua_RoomSSW_hns` and `SSAqua_RoomSW_hns`: passenger introductions, defeat and post-battle dialogue, the twins' double battle and cabin exits. Sean and Lyle now speak naturally on either leg of the voyage.

## Shared events and Route 34 Day Care

Checked the event bindings and warp destinations of these rooms against the shared attendant, Rock Smash and Strength scripts. The Rusturf story update checks the current map; rocks on distant routes cannot advance that event. Multiplayer sessions and boulder puzzles still require runtime tests.

- `CanalaveCity_PokemonCenter_2F_sinnoh`
- `CelesticTown_PokemonCenter_2F_sinnoh`
- `FightArea_PokemonCenter_2F_sinnoh`
- `FloaromaTwon_PokemonCenter_2F_sinnoh`
- `HearthomeCity_PokemonCenter_2F_sinnoh`
- `JubilifeCity_PokemonCenter_2F_sinnoh`
- `MtEmber_RubyPath_1F_Frlg`
- `MtEmber_RubyPath_B1F_Frlg`
- `MtEmber_RubyPath_B1F_Stairs_Frlg`
- `MtEmber_RubyPath_B2F_Frlg`
- `MtEmber_RubyPath_B2F_Stairs_Frlg`
- `MtEmber_SummitPath_2F_Frlg`
- `OreburghCity_PokemonCenter_2F_sinnoh`
- `PokemonLeague_NorthPokemonCenter_2F_sinnoh`
- `PokemonLeague_SouthPokemonCenter_2F_sinnoh`
- `ResortArea_PokemonCenter_2F_sinnoh`
- `SeafloorCavern_Room2`
- `SeafloorCavern_Room5`
- `SeafloorCavern_Room8`
- `SnowpointCity_PokemonCenter_2F_sinnoh`
- `SnowpointTemple_B2F_sinnoh`
- `SolaceonTown_PokemonCenter_2F_sinnoh`
- `SunyshoreCity_PokemonCenter_2F_sinnoh`
- `SurvivalArea_PokemonCenter_2F_sinnoh`
- `TurnbackCave_Room1_sinnoh`
- `TurnbackCave_Room2_sinnoh`
- `TurnbackCave_Room3_sinnoh`
- `VeilstoneCity_PokemonCenter_2F_sinnoh`

Also read the local conversations and checked the gift attendant in `EternaCity_PokemonCenter_F2_sinnoh` and `SandgemTown_PokemonCenter_2F_sinnoh`. All five Sinnoh gift attendants now use the distribution visibility flag and refresh it on entry. A failed Eon Ticket delivery preserves eligibility.

In `Route34_DayCare_hns`, reviewed the four NPC bindings and the four encyclopedia signs. Separated the overlapping walking Pokémon and replaced the clerk’s unsupported Odd Egg offer.

## Johto approach to the League

- `Route26_hns` and `Route26North_hns`: checked the trainer bindings, badges and League dialogue, Gaven and Beth's registration and rematches, pickups and exits. Jake and Joyce have playable copies on the northern map. Beth's opponent is no longer named using the Hoenn rival placeholder.
- `Route26_House1_hns` and `Route26_House2_hns`: checked the healing conversation, both book prompts, the seven siblings' map bindings and the two house returns. The letter and four siblings' conversations no longer suggest an unimplemented reward. These four additional outdoor maps received a targeted dialogue check only.
- `Route27_hns` and `Route27_House_hns`: checked the border conversation, trainer and rematch branches, pickups, falls sign and cave and house destinations. The border greeting also fits a return visit. The TM37 explanation now accounts for types immune to sand damage.

## League gate, Route 28 and Tohjo Falls

- `ReceptionGate_hns`: checked the physical badge checkpoint, its forced step back, the three guards and the four destinations. The east guard specifies the Johto League. The officer acknowledges the returning Johto Champion and the open road to Viridian.
- `Route28_hns` and `Route28_House_hns`: checked the signs, wildlife, static encounter, pickup, house and exits. Restored the Flamethrower TM pickup and removed a promise of an unspecified gift from the celebrity's conversation.
- `TohjoFalls_Cavern_hns` and `TohjoFalls_GiovanniRoom_hns`: checked the Heart Scale, entrances, radio, absent Giovanni and seven breakable rocks. Each rock now has its own temporary visibility flag.
- A follow-up search located other item balls wired to empty scripts. Restored pickups with matching existing items on Route 32, at Lake of Rage, Union Cave B1F, Mt. Mortar 1F South, the Goldenrod store basement and underground storage, Ice Path 1F, Rocket Hideout B2F and Burned Tower B1F. These are targeted pickup checks. Imported move names without a corresponding TM in this build still need a design decision.

## Ice Path

- `IcePath_1F_hns`: reviewed the three pickups, two hidden items, alternating wildlife, the skipped Kimono Girl event and both outside exits.
- `IcePath_B1F_hns` and `IcePath_B2F_hns`: checked the puzzle signs, skip destination, pickups, Chien-Pao encounter and four pairs of boulder flags. Fixed Strength recognition for the Johto objects; landed boulders stay in place. The sign explains the holes and the puzzle shortcut waits for its warp.
- `IcePath_B3F_hns` and `IcePath_B4F_hns`: checked the alternating Delibird and Swinub, ten breakable rocks, hidden items, Never-Melt Ice and ladders. The party menu now recognizes the regional breakable rocks. Checked reciprocal destinations for all five floors. Solving the puzzle and interacting with the rocks in a ROM remain untested.

## Johto gym badges and guide dialogue

Cross-checked all eight gym leader map bindings against the eight badge-award scripts, the local guide and statue branches, and the first-battle team data. Imported victory flags were never set by these leaders. The local branches now use the badges already stored in existing saves.

- Violet, Azalea, Goldenrod, Ecruteak, Cianwood, Olivine, Mahogany and Blackthorn: checked guide advice and recognition after victory. Removed the obsolete Blackthorn guide branch sending players to the Dragon's Den to claim a badge already awarded in the gym.
- Cianwood Pokémon Center: checked the nurse, guide, passengers, bookshelf, clock, respawn and return warp. The guide recognizes the Storm Badge and the fisher no longer promises an unavailable Pokémon.

This pass covers badge and dialogue integration; it does not certify every movement in the gym puzzles. Playtesting before and after each victory remains pending.

The Sinnoh comparison covered the two plaque states at all eight gyms. Seven displayed the rival placeholder as a certified challenger regardless of story progress. Plaques now show the gym and leader on arrival, then the player's name after the corresponding Sinnoh badge. Sunyshore's leader and certified trainer list are on separate lines. This is targeted source coverage of the plaques.

## Moomoo Farm and multi-item rewards

- `Route39_Barn_hns` and `Route39_FarmHouse_hns`: checked the actual shared scripts bound to the twins, Miltank and both farmers, berry refusal, recovery after seven berries, milk sales, both house exits and repeat dialogue. The farmer's wife now remembers whether Leftovers have already been delivered when six bottles of milk will not fit.
- `Route39_hns`: checked the trainers, grazing Miltank, pickups, signs and the farm entrances. Headbutt advice now refers to eligible trees. The imported Drain Punch pickup still has no matching TM in this build.
- Targeted Kanto follow-up: the Pewter Museum curator and the elder in Lavender's Volunteer Pokémon House now resume their reward bundles at the first undelivered item. Previously completed quest values are unchanged. Script-level retry tests covered every item, repeated failure, successful completion and subsequent interaction; ROM testing remains pending.


## Route 38 and the Ecruteak gate

- `Route38_hns`: checked six trainers, Chad's registration and rematch branch, both twins' shared scripts, berries, visible and hidden items, signposts, connections and the gate warp. Olivia now reports the milk shortage before the seventh berry and the reopened shop afterwards.
- `Gate_EcruteakCity_Route38_hns`: checked the officer and both return warps. The officer recognizes the Hoenn title without assuming the protagonist was born there.

## Ecruteak dialogue and Johto stores

- Reviewed local dialogue and event bindings in Ecruteak's exterior, homes, theater, Pokémon Center, mart and tower offices. Updated the Lake of Rage reports, removed the theater reward rumor, and made the sage acknowledge the Fog Badge. Failed Dowsing Machine and Rainbow Wing deliveries can be retried.
- Restored shopping in six Johto marts whose clerks had a greeting or an empty inventory. The shared stock starts with essentials and expands after earning the Hive and Mineral Badges. This was a targeted clerk check outside Ecruteak.
- ROM verification remains pending for the shop menus and tower checkpoint.

## Burned Tower

- Reviewed both floors, including the hidden original-story NPCs, trainer dialogue, statue scripts, pickups, boulder, Chi-Yu and the stair and hole destinations.
- Followed the basement scene into the Raikou and Entei roamer registration and Suicune's Tin Tower visibility check. The Ecruteak witness now uses the same release flag: the first visit no longer starts with a report of a scene the player has yet to trigger. The scene still runs only once.

## Bellchime Trail and Tin Tower

- Reviewed Bellchime Trail and the ten Tin Tower maps, from the ground floor to the roof, including Morty's hidden scene, the guardians' dialogue, item and statue events, stair and teleport destinations, and the two active legendary encounters.
- Ho-Oh and Suicune now mark the encounter complete after a catch or victory. A loss does not consume either encounter. Visibility on return still follows the Rainbow Wing or Burned Tower requirements.
- Removed a sage's suggestion of an Unown side quest. Kept the tower legend and the clue about Suicune. The old off-map roof warp and hidden original-story actors remain outside the active route. Runtime testing of the climb and battles remains pending.

## Whirl Islands

- Reviewed the seven Whirl Islands maps from the surface entrances to Lugia's chamber, including the pickups and hidden items, Strength boulder, Tentacruel binding, hidden theater actors, and reciprocal warp destinations.
- Lugia still requires the Silver Wing. Defeat by Lugia keeps the encounter available on return, and victory or capture marks it complete. Battle and traversal remain pending in ROM.

## Route 41

- Read the ten swimmers' battle dialogue, checked the four cave entrances and their returns, and followed the paired whirlpool objects into the shared badge check and four movement branches. Confirmed that the Johto initializer hides the optional Tentacruel battles.
- Mathew now gives directions that match the cave entrances and their separate paths. George's challenge no longer suggests a Pokémon loan that his script cannot handle. Whirlpool movement still needs verification in ROM.

## Route 40

- Reviewed the swimmers, shore NPCs, rock and Krabby interactions, and links to Route 41, Olivine and the tournament gate. The youngster now points to the local World Tournament instead of Hoenn's Trainer Hill. Monica's dialogue matches the weekday family letter. The gate was already recorded in the transit-map pass.

## Olivine Lighthouse

- Read the lighthouse trainers' dialogue and checked Huey's rematch, the item bindings, Amphy, the hidden Jasmine scene and the active Iron Crown encounter. The lighthouse staff and visitors now agree that Amphy has recovered before the player arrives in Johto. Jasmine's current gym duties also match the revised dialogue.
- Checked the port's active clerk binding and Jasmine arrival hook. The imported Swagger pickup still has no matching TM. Lighthouse traversal and the arrival scene remain pending in ROM.

## Olivine harbor

- Reviewed both port maps, including their shared doorway, sailor destination menu, hidden Oak and Sabrina scenes, fishing conversations and Jasmine's first-arrival hook. The dock fisherman now gives the Slateport destination before the Johto League and the Vermilion route after the same flag that unlocks the sailing option. Arrival movement and boarding remain pending in ROM.

## Olivine homes and café

- Reviewed the three houses and the café, including both fishing-rod responses, the neighbor's shared dialogue, the siblings, the sailors and the hidden Jasmine scene. Tim no longer uses an unset species buffer, the sailor explains Strength without promising a gift, and the angler checks that the Good Rod was delivered before giving fishing advice.

## Olivine exterior and Pokémon Center

- Reviewed the exterior and Center events, signs, NPCs, building links, healing and respawn. The radio fan recognizes the actual Kanto League flag. Her greeting no longer offers an Aurora Ticket without enabling the ferry; Cozmo handles that ticket and its ferry unlock.
- Replaced the inert Charge Beam pickup with Shock Wave, a supported Electric TM. The Center fisher now describes the café sailor's advice consistently.

## Cianwood exterior, houses and pharmacy

- Reviewed the exterior, three houses and pharmacy. Checked the house returns, signs, smashable rocks, hidden construction NPC and links to the gym, Center and Safari Zone route.
- The pharmacist acknowledges Amphy's recovery, Kirk talks about his Shuckle without offering a loan, and the island advice identifies the badge that gates whirlpool crossings.

## Cianwood to the Safari Zone

- Read and checked the gate, Cliff Edge Cave, Routes 47 and 48, and Embedded Tower. Traced the gate and cave exits, four paired trainers, Route 47 pickups, shared wildlife scripts and the hidden Rayquaza encounter.
- The gate gives the route numbers and explains the Safari Balls. The cave visitor describes the ladders. The tower historian stays available independently of the imported Viridian Gym flag. Runtime traversal remains pending.

## Full narrative pass: Kanto, Sevii Islands, Johto and Sinnoh

Every map directory ending in `_Frlg` (410), `_hns` (242) and `_sinnoh` (401) was dumped with
`/tmp/se/dump.py`, which applies the regional world-state initializers
(`se_postgame.inc`, `se_johto_state.inc`, `se_sinnoh_state.inc`), drops objects whose hide flag
those initializers set, prunes script branches decided by known flags and variables, skips
coordinate events whose trigger variable can no longer match, and prints every text that a
visible NPC, sign or trigger can still show.

Coverage, stated precisely:

- 828 maps produced output (306 Kanto and Sevii, 201 Johto, 321 Sinnoh); 756 of them show at
  least one text (272, 182 and 302). The other directories have no visible event in the
  post-story state. An earlier version of this section said 849; that was an addition error.
- Read in full: NPC, sign, item-ball and trigger text in the post-story state.
- Not read in full: trainer battle text, which was filtered by story keywords; scenes hidden in
  the post-story state (story cutscenes behind flags the initializers set); Hoenn, where only Super
  Emerald additions and text naming another region's places were checked.
- This pass does not replace the per-map tracking table above: maps still marked Pending there
  stay pending for runtime checks (travel, NPC movement, music, lighting).
- Runtime tested in a built ROM: Goldenrod GAME CORNER clerk and the Celestic elder's HM Surf.

Fixed in this pass:

- Kanto: the Viridian GYM, Oak's Sinnoh-starter and Shiny Charm lines now match the HGSS
  league (Lance is CHAMPION, Red waits on Mt. Silver, three regions conquered). Blue no longer
  mentions a Cinnabar meeting that does not happen. Fuchsia's GYM guide, lass and Safari
  warden refer to Janine. Lorelei and Agatha are described as former ELITE FOUR members, Lance
  as CHAMPION. Present-tense Rocket references in Cerulean, Route 4, Lavender, Vermilion,
  Saffron's letter, Pewter, Silph 5F/8F, Mt. Moon and the S.S. Anne now describe the past. The
  Game Corner signs no longer call it the Rocket Game Corner.
- Cerulean robbed house: the hiker now gives TM28 (the grunt who returned it is hidden).
- Two Island: the shop starts with its full stock (`VAR_MAP_SCENE_TWO_ISLAND` = 4), and Lostelle
  no longer greets the visitor as her rescuer. Kanto state version 6.
- Five Island: the meadow boy, fisher and landowner thank the CHAMPION once the warehouse step
  of the Rocket quest is done.
- Vermilion: the S.S. Anne old man and the Snorlax notice match the docked ship and the clear
  road. Saffron NPCs no longer mention a Viridian contest hall, the Power Plant machine part or
  the Copycat house being replaced by the station.
- Johto: Azalea (charcoal kiln, Kurt's granddaughter), Mahogany (Pokémon Center, shop, house,
  gramps), Lake of Rage, Route 43 and the Radio Tower 3F now match the cleared Slowpoke Well,
  Gyarados and Radio Tower events. Rocket lines stay while the matching quest step is active.
  Bill's mother, the Goldenrod beauty, the name rater's TV news, the flower shop, Violet's
  Sudowoodo rumor, Elm's wife, the New Bark neighbor, Blackthorn's cooltrainer and Meara on
  Mt. Silver were rewritten. The Goldenrod coin clerk now says GOLDENROD GAME CORNER instead of
  Mauville.
- Sinnoh: Mt. Coronet and Galactic HQ grunt trainers are hidden after the story
  (`FLAG_SN_HIDE_SP_GRUNT1`); the tunnel room keeps the reformed trainers written in the
  earlier pass. Charon no longer stands in the HQ control room while he hides in the
  warehouse. The Galactic speech hall is hidden and its flags set; `FLAG_SN_GALACTIC_LEFT_LAKE_VALOR`
  is set so HQ staff use their post-story lines. Sinnoh state version 5.
- Sinnoh: the Celestic elder gives HM SURF without the hidden Cyrus battle. The Mt. Coronet 2F
  Looker double is now a hiker who gives the Black Flute. Eterna, Floaroma, Galactic HQ, Route
  210 café, Route 215 gate, Route 206 (Dawn's father), Oreburgh, Twinleaf, Solaceon Ruins and
  Spring Path NPCs were rewritten for the post-story state. Placeholder words from Platinum
  ("a that") were replaced in Jubilife TV, Veilstone, Solaceon, Route 208 and Turnback Cave.
  The Route 208 Berry Master points to Floaroma instead of Rustboro, and the coin seller shared
  by Celadon and Veilstone no longer names Celadon.

Checked in ROM: Goldenrod coin clerk and Celestic elder gift. `make check-se` reports 0
problems and no changed text exceeds the 216-pixel message box.

### Follow-up review fixes

- HM gifts added by Super Emerald in Sinnoh (Celestic elder's Surf, Jasmine's Waterfall in
  Sunyshore, Riley's Strength on Iron Island) now check `VAR_RESULT` after `giveitem` and only set
  the received flag when the item was actually given; otherwise the bag-full message shows and the
  NPC offers it again.
- Oak's Sinnoh-starter line now names the sixteen BADGES of JOHTO and KANTO separately from the
  journey that started in HOENN.
- Coverage figures above corrected (828 maps with output, not 849) and the limits of the pass
  written out.


## Regression pass after dae2e36217

ROM: built from dae2e36217 plus this commit's changes. Each test starts a new game with
`/tmp/mktest.py`, which places the player on the map and sets the listed flags and variables
in `NewGameInitData`. The regional world state then runs as it does on arrival. No older
save was available, so updating an existing save is untested.

### Accessibility classifications

- Ice Path B4F: the "no warp leads here" note was wrong. The reference search missed the
  warps in B2F and B3F. Fixed in the table and ROM-tested in both directions.
- Mt. Silver Moltres room: the same search error. It is reached from the Waterfall Room by
  SURF and has no visible event. Code only.
- A fresh search of every warp, connection and script reference finds no other map marked
  unreachable that has a way in. Lake Valor (drained) and Lake Verity (low water) are only
  referenced by wild encounter data. TestMap1/2 are not in `map_groups.json`, so they are
  never built.
- Kanto and Sevii: the only maps marked unreachable are the 25 S.S. Anne maps. Each has a
  single row in the review log, written as unreachable, and the log keeps no history, so it
  cannot show which maps were counted as reviewed in the earlier "330 reviewed / 2
  unreachable" report. The 23-map difference matches the S.S. Anne set. The cause is the
  Kanto state (`VAR_MAP_SCENE_VERMILION_CITY` = 3, `FLAG_HIDE_SS_ANNE`) together with the
  pier trigger described in the table. ROM: walking down the pier opens the SEAGALLOP menu.

### Results

| Test | Setup | Steps | Result |
|---|---|---|---|
| Ice Path B2F↔B4F | B2F (15,15) | Right onto the ladder, step off, back on | OK in both directions |
| Ice Path B3F↔B4F | B3F (13,8) | Right onto the ladder, step off, back on | OK in both directions |
| Vermilion pier | (23,31), Kanto state | Down onto the pier | Ticket check, then the SEAGALLOP menu; no S.S. Anne |
| Rocket step 6, full bag | VAR_SE_ROCKET_QUEST 6, Giovanni beaten, POKé BALLS pocket full | Talk twice | "BAG is full" both times, quest stays at 6, Giovanni stays |
| Rocket step 6 | same, bag not full | Talk | MASTER BALL received, farewell, Giovanni leaves |
| Two Island shop | Kanto state, Hoenn CHAMPION | Talk, Buy | "Distant lands" greeting, full stock (ULTRA, REPEAT, TIMER BALL, drinks, LAVA COOKIE) |
| Sinnoh League door | 0 SINNOH badges, before the fix | Walk north | **Bug**: walked straight into AARON's room |
| Sinnoh League door | 7 badges (no ICICLE, BEACON owned), after the fix | Talk to the guards | "You haven't obtained all the BADGES." |
| Sinnoh League door | 8 badges, after the fix | Talk to the guards | Guards step aside, "go forth" |
| WILL, first visit | VAR_MAP_SCENE_POKEMON_LEAGUE 1 | Talk | "Allow me to introduce myself" |
| WILL, rematch | + FLAG_SE_KANTO_COMPLETE | Talk | "So you've returned" |
| AARON, first visit | none | Talk | First-visit greeting |
| AARON, rematch | FLAG_SE_SINNOH_LEAGUE_CLEARED | Talk | "You're back!" |
| Unova starter trio | party full + boxes with 0 / 1 / 2 / 3 free slots | Talk | 0, 1, 2: "need room for three", nothing given. 3: all three given |
| Night, Seven Island | clock 23:00 | Enter and leave the Center, wait 65 s | Night tint outdoors, none indoors; Center windows and door stay lit (pixel count) |
| Night, Veilstone Dept. Store | clock 23:00 | Enter and leave | Glass door stays lit before and after (pixel count) |
| Vermilion → Canalave | JOHTO and CANALAVE tickets, Johto League | Sailor menu → CANALAVE | Boards the S.S. AQUA with the Canalave announcement |
| S.S. AQUA arrival | cruise state 3, destination 4, first Sinnoh arrival | Talk to the door sailor | Disembarks at Canalave, DAWN's welcome scene plays |

### Fixed in this pass

- Sinnoh League: the door guards now stand in front of the door until they let the player
  through, as in Ever Grande. Before, nothing blocked the door.
- Sinnoh gyms can be beaten in any order, so the following now count badges
  (`GetSinnohBadgeCount`) instead of testing one leader's badge:
  - the League guards (all eight)
  - the stock of the generic Sinnoh marts (1, 3 and 5 badges)
  - the Sandgem, Jubilife, Oreburgh and Floaroma marts
  - the Jubilife and Twinleaf NPCs
  - the Sunyshore Center "eight badges" line
- Gym text no longer states Platinum's badge counts, which were wrong both for this badge
  order and for any free order. This covers Gardenia, Maylene, Fantina, Byron, Volkner and
  the Canalave and Sunyshore guides. The texts also no longer promise obedience levels:
  obedience and field moves follow the Hoenn badges.

### Notes and pending

- No map sets `night_music`, so the music is the same by day and night everywhere. This is
  not a regression.
- Corrected in the next pass: the Veilstone Dept. Store's front windows do light up at night,
  in the same lit color as the glass door.
- Pending, not run in ROM:
  - loading an older save (none available)
  - Hoenn League first visit and rematch (Emerald scripts, unchanged)
  - walking a full 90-step crossing (the step counter is shared with the S.S. TIDAL code,
    which was read)
  - the Sinnoh mart tiers by badge count (code only)
  - Giovanni's battle itself (the test team lost; the reward was tested with the battle
    flag set)

## Regression pass 2 (after e63d81f2f5)

ROM: built from e63d81f2f5 plus this commit's changes, using the same new-game test harness.
No older save was available, so compatibility with old saves is still untested.

### Accessibility method

- Warp graph from INSIDE_OF_TRUCK. It follows:
  - map warps and connections, including dive and emerge;
  - every `warp*`/`setwarp` reachable from a map's own scripts, including shared labels
    they call (followed transitively);
  - travel done in C: the SEAGALLOP, the Battle Pyramid, secret bases and the Trainer Tower.

  1564 of 1578 maps are reached. The 14 that are not are all unused:
  - Emerald: three CaveOfOrigin_UnusedRubySapphireMap, ContestHall, six UnusedContestHall,
    and the two Shoal Cave high-tide rooms (loaded only through `setmaplayoutindex`);
  - Platinum: Lake Valor (drained) and Lake Verity (low water).
- Physical check: a walk over collision and elevation from each map's real entrances, allowing
  SURF, ledges and waterfalls, and treating doors as entered from an adjacent tile. It is only
  a heuristic. It reads Sinnoh stairs as walls (ROM: Route 216's snowfield is reached by a
  ladder) and does not model puzzle metatiles that scripts change (League doors, New Mauville
  barriers), SURF on dive maps, or FRLG ledges. Its results are used only to choose ROM checks.
- Found through it and confirmed by ROM screenshots: the ROUTE 210 NORTH pocket with the DRACO
  METEOR house, the trainer Patrick and its items is closed by cliffs. See the table.
  Decision pending: add a path or ROCK CLIMB.

### Continuity between regions (fixed)

| Map | Before | Steps | Expected | Observed before the fix | After the fix (ROM) |
|---|---|---|---|---|---|
| Vermilion pier / ferry sailor | Kanto state, no RAINBOW PASS | Walk onto the pier | You need BILL's pass | "Ah, you have a RAINBOW PASS", then the SEAGALLOP | Explains the pass and BILL, walks the player back; repeats each time. With the pass: SEAGALLOP menu |
| New Bark lab (ELM) | JOHTO LEAGUE cleared, no CANALAVE TICKET | Talk twice | A pointer to BIRCH's CANALAVE TICKET | Nothing pointed back to HOENN | First talk: MAGNET TRAIN PASS, then BIRCH's message. Second talk: the reminder |
| Oak's lab | KANTO rematch won and SINNOH already won | Talk | Four regions | "Three regions conquered", ROWAN as a stranger | "Four regions conquered", ROWAN "whom you've met in SINNOH". The other order keeps the original text (code) |
| Littleroot house (Norman after the HoF) | First HoF | TICKET scene | A hint that Norman has more at the GYM | He only went back to the GYM | He asks the player to come and see him at PETALBURG GYM (text, code only) |

Also checked in code with no change needed:
- the HOENN → JOHTO → KANTO → SEVII → SINNOH chain: the JOHTO TICKET from Norman, the
  JOHTO LEAGUE gates, Oak sending the player to BILL, and BILL's pass;
- the Rocket trail: OFFICER → MAHOGANY → FIVE ISLAND (with the pass hint) → CELADON;
- the Hearthome contest lobby, which reuses the Lilycove scripts: the local ids match object
  for object and no text names Hoenn;
- the Sinnoh lines that call the player "CHAMPION of HOENN and JOHTO", which stay true in
  either order.

### ROM tests

| Test | Setup (prepared or natural) | Result |
|---|---|---|
| S.S. TIDAL crossing | Prepared: boarding state toward Olivine, first Johto arrival. Natural: SCOTT's scene, five walks along the corridor, talking to the exit sailor | Arrival announced after the steps; disembarks at Olivine; JASMINE's first-arrival scene |
| Pokémon Center music | Seven Island, night, enter and leave | Recorded audio: the inside and outside spectra differ (distance 0.43–0.48). The first outdoor seconds are silent because the harness starts directly on the map |
| Center and mart music (code) | All maps | 64 Centers use MUS_POKE_CENTER; Hearthome used MUS_RG_POKE_CENTER and is now aligned. Non-mart shops in Mahogany, Cianwood and Goldenrod use the town theme, as in HGSS |
| Veilstone Dept. Store at night | Clock 23:00, player 3 tiles to the side, egg in the party so no follower | Glass door and front windows lit before and after. The door animation was not captured (a wandering NPC and the test alignment) |
| ROUTE 210 NORTH pocket | Placed inside | Closed by cliffs, see above |
| ROUTE 216 snowfield | Placed in the snow | Ladder and stairs connect it: the physical check was wrong here |

### Pending

- A natural playthrough from Hoenn without prepared flags is not feasible with this harness;
  each test starts a new emulator and is driven blind. Every test above starts from a
  prepared state, and only the steps listed as natural were played.
- A full route through each region, and the first win of each League.
- The Veilstone door animation.
- Old saves.
- ROUTE 210 NORTH and ROUTE 213 pockets: decide whether to add a path or ROCK CLIMB.

## Regression pass 3 (after a37a636d36)

### Map count reconciliation

- AUDIT.md has 1580 unique rows: Hoenn 527, Johto 242, Kanto and Sevii 410, Sinnoh 401.
  `data/maps` has 1580 folders but only 1578 `map.json` files, all listed in `map_groups.json`,
  with no duplicate map id.
- The two extra rows are TestMap1_hns and TestMap2_hns: leftover folders that are never built.
  They are now marked "not built", so 1578 rows correspond to real maps.
- Three levels, each a subset of the one before:
  - Connected in the data: 1564 of 1578 maps, from the warp, connection and script-warp
    graph described in pass 2.
  - Reachable in a real game: 1537. That is the 1564 above minus the 25 S.S. Anne maps (closed
    by the Kanto state) and the two pocketed Sinnoh houses waiting for the map edit. All other
    gates open during normal play: tickets, badges, League flags, the RAINBOW PASS.
  - Walked in a ROM test: 37 maps (list below). These are spot checks, not a full
    playthrough.

ROM-visited maps (this pass and passes 1 and 2): CanalaveCity_sinnoh, CeladonCity_Frlg, GoldenrodCity_hns, IcePath_B2F_hns, IcePath_B3F_hns, IcePath_B4F_hns, LilycoveCity, LittlerootTown_MaysHouse_1F, LittlerootTown_ProfessorBirchsLab, NewBarkTown_Lab_hns, OlivineCity_PortInside_hns, OneIsland_Harbor_Frlg, PalletTown_ProfessorOaksLab_Frlg, PetalburgCity_Gym, PokemonLeague_AaronRoom_sinnoh, PokemonLeague_ChampionRoom_sinnoh, PokemonLeague_ChampionsRoom_Frlg, PokemonLeague_HallOfFameRoom_sinnoh, PokemonLeague_LoreleisRoom_Frlg, PokemonLeague_NorthPokemonCenter_1F_sinnoh, RocketHideout_B4F_Frlg, Route210_North_sinnoh, Route213_FootstepHouse_sinnoh, Route213_sinnoh, Route216_sinnoh, SSAqua_1F_hns, SSTidalCorridor, SafariZone_Center_RestHouse_Frlg, SandgemTown_sinnoh, SevenIsland_Frlg, SevenIsland_PokemonCenter_1F_Frlg, SlateportCity_Harbor, TwoIsland_Frlg, VeilstoneCity_DepartmentStore_1F_sinnoh, VeilstoneCity_sinnoh, VermilionCity_Frlg, VermilionCity_PokemonCenter_1F_Frlg.

### Fixed in this pass

| Map | Before | Steps | Expected | Observed before | After the fix (ROM) |
|---|---|---|---|---|---|
| PetalburgCity_Gym | Game clear; Norman rematch ready (`VAR_PETALBURG_GYM_STATE` 8) | Talk to Norman twice | JOHTO TICKET first, then the rematch | State 8 sends every talk to the rematch, so a player who arrives after the rematch unlocks never gets the JOHTO TICKET | Talk 1: the full ticket speech and the JOHTO TICKET. Talk 2: the rematch greeting |
| PokemonLeague_ChampionsRoom_Frlg | `FLAG_SE_KANTO_COMPLETE` and `FLAG_SE_SINNOH_LEAGUE_CLEARED` | Walk in | LANCE counts four regions | "has seen three regions" | "has seen four regions". Without Sinnoh, the original line is kept (code) |

### ROM tests

| Test | Prepared flags | Played with the normal controls | Result |
|---|---|---|---|
| Post-Hoenn-League home scene | `FLAG_SYS_GAME_CLEAR`, `FLAG_IS_CHAMPION`, Hoenn badges, intro state 7, houses state 3, Dad visible, gym state 7 | Start on the 1F stairs and advance the scene | DAD gives the S.S. TICKET and says "come and see me there, I have something for you, too" |
| Petalburg Gym | Same flags, gym state 8 | Two talks | See the fixes table |
| Birch's lab | Same flags + Johto League + JOHTO TICKET | Talk | CANALAVE TICKET speech and explanation |
| Slateport harbor | Same flags + both tickets + Johto League | Talk → CANALAVE | Menu OLIVINE / VERMILION / CANALAVE; boards the S.S. TIDAL with the CANALAVE announcement |
| ELM (pass 2) and the 90-step crossing to Olivine (pass 2) | See pass 2 | | Unchanged |
| Sinnoh Hall of Fame | 8 Sinnoh badges, Johto League | Start where CYNTHIA's script warps the player | CYNTHIA's lines, save, HALL OF FAME record, respawn in SANDGEM |
| CYNTHIA battle | Strong test Mewtwo | x pressed repeatedly | Not finished: the test Mewtwo kept falling asleep. First League wins stay pending |
| LANCE Kanto rematch, four regions | See the fixes table | Walk in | OK |
| Route 213 House 2 | — | Walk all directions from both sides | Isolated (see the table) |
| Veilstone Dept. Store door, night | Egg in party (no follower), clock 23:00 | Up into the door, Down to exit, shots every ~0.05 s | Opening shows a dark doorway, fade, interior. On exit the door opens, the player steps out and the door closes; the glass is lit before and after, with no flicker |
| Night in each region | Clock 23:00 | Stand by each Center | Lilycove, Goldenrod, Celadon (plus Seven Island and Veilstone from pass 2): night tint, lit Center windows and doors, lit house windows |
| Mart music | — | Lilycove Dept. Store | Not done: the test did not get the player through the door. Pending |

### Hoenn maps that lead into new content (code review)

Each Hoenn hook into Super Emerald content was checked:
- AncientTomb, DesertRuins and IslandCave (Regieleki, Regidrago and Regigigas setup).
- The tickets given after the game is cleared:
  - FallarborTown_CozmosHouse: AURORA TICKET;
  - Route104_MrBrineysHouse: OLD SEA MAP;
  - VictoryRoad_1F: MYSTIC TICKET from Wally;
  - LittlerootTown_ProfessorBirchsLab: EON TICKET and CANALAVE TICKET;
  - PetalburgCity_Gym: JOHTO TICKET.
- The ship hooks in SSTidalCorridor and SlateportCity_Harbor.

Every ticket gift uses `giveitem`, which prints its own "no room" message. The "received"
flag is only set after the item is delivered, so a full bag leaves the gift available for
later without duplicating it.

### Still pending

- A natural playthrough without prepared flags.
- First League wins played through to the end (blind battles did not finish).
- Mart music on entering and leaving.
- Loading an old save: none available.
- The Route 210 North and Route 213 pockets, until the owner's map edit.

## Regression pass 4 (start: 82abda5a59)

- Start: master 82abda5a59. It contains the owner's Route 210 North / Route 213 edit.
  Porymap also dropped the redundant `"type": "object"` fields and moved `floor_number`;
  `layouts.json` still has the same 1390 layouts with the same content.
- Integrated branches (no commits outside master): audit/pulido-integral-2026-11 (PR #1),
  cambios-oier, cambios-oier-tilesets, upcoming. Not integrated, upstream commits only:
  all-contributors/add-Blackforest92 (2), upcoming-decap (30).

### New accesses (owner's map design kept as is)

| Map | Tiles changed | ROM walk |
|---|---|---|
| Route210_North_sinnoh | (84,7)–(85,7) and (66,15)–(67,15): wall → metatiles 0af/0cf, collision 0, elevation 0 | From (84,9) up to the house door, enter, leave, back down. From (66,17) up into the meadow, across it and up to PATRICK's line of sight; he challenges the player ("DRAGON TAMER PATRICK"). The ZINC ball at (81,9) is on the walkable path (code) |
| Route213_sinnoh | (77,0)–(77,2): elevation 3, stairs, collision 0 | Up and down the stairs between (77,3) and (77,0); house 2 entered from (74,5) |

### Duplicates

Confirmed and fixed:
- **Oreburgh Gate.** Two hikers stood side by side at (3,17) and (6,18), and both explained
  ROCK SMASH and the COAL BADGE.
  - The hiker at (6,18) keeps the HM gift. His follow-up line now says the HOENN BADGES
    already allow the field move, which is how this game works.
  - The hiker at (3,17) now points to the basement (treasure, ROCK SMASH, STRENGTH).
  - The badge-dependent branch (SE_OreburghGateHiker_NoBadge) was removed; nothing else
    used it.
  - ROM: the new hint shows.
- **Vermilion.** Two service sailors stand side by side and run different services:
  - the SEAGALLOP to the SEVII ISLANDS, which needs BILL's RAINBOW PASS;
  - the S.S. AQUA / S.S. TIDAL to OLIVINE, SLATEPORT and CANALAVE, by ticket and League flag.

  The second one used to open straight on "Where would you like to sail?". He now introduces
  himself as S.S. AQUA crew and sends the player to the SEAGALLOP crew for SEVII (ROM). The
  third sailor at (31,30) is flavour only and was kept.
- **BYRON** stood both at the Canalave Gym and in the Iron Island house (a leftover from a
  story scene), and **MAYLENE** both at the Veilstone Gym and in the Snowpoint Center.
  - Both are now hidden through FLAG_SE_HIDE_IRON_ISLAND_BYRON (0x32FB) and
    FLAG_SE_HIDE_SNOWPOINT_MAYLENE (0x32FC), set in SE_EventScript_SinnohOnTransition.
  - Flags were used instead of deleting the objects, so no local ids shift.
  - ROM: no Maylene in the Snowpoint Center.
- **WALLY** waited at Hoenn's Victory Road after the HoF and in Johto at the same time.
  - VictoryRoad_1F now hides him once Johto has been visited (FLAG_SE_JOHTO_INITIALIZED).
  - So that his MYSTIC TICKET is never lost, the Johto and Kanto WALLY scripts also give it
    if it was not received. The flag prevents a duplicate (code).

Similar characters kept because they have distinct roles:
- New Bark "WOMAN": Ethan's mother, not the player's.
- DAWN: shown in Canalave only for the arrival scene.
- The leaders at the Battleground and the Villa: they appear by day, as in Platinum.
- CYNTHIA at Sendoff Spring: postgame flavour; the Champion Room is the battle stage.
- LANCE in the Champion Room and the HoF: same scene.
- Quest characters: their stages do not overlap.

### CI, save format and text width

- `.github/workflows/build.yml`: build-firered and build-leafgreen removed (Emerald is the
  only target). The `build` job now needs [build-emerald, release, test].
- Save format, measured in the game build and the test build:
  - SaveBlock1: 15192 bytes, including the Johto/Kanto/Sinnoh extFlags block
    (EXT_FLAGS_START 0x2000, 0x1300 flags);
  - SaveBlock2: 3884 bytes;
  - SaveBlock3: 924 bytes;
  - PokemonStorage: 34144 bytes.

  `test/save.c` now pins these values, so any accidental layout change fails CI.
  `make check TESTS=SaveBlock`: 3/3 PASS.
- Item descriptions shortened: SILVER WING ("colored feather that" was 110 px), SECRET POTION
  (108 px) and LUNAR WING (106 px). `make check TESTS="Item descriptions"`: PASS.
- Save round trip in ROM: save at Vermilion, close mGBA, reopen with the same .sav,
  CONTINUE: the game resumes at the same spot. No older .sav is available, so loading a save
  from an earlier version stays pending.

### ROM size

Same build configuration, before and after this pass: 33,085,364 → 33,085,360 bytes used of
33,554,432 (98.60%), leaving 469,072 bytes free.

### Still pending

- A full line-by-line reading of the 326 Hoenn maps that are unchanged from Emerald. Their
  rows say "vanilla". Only their links to new content were checked (pass 3).
- First League wins played in battle through to the end.
- Mart music on entering and leaving.
- A natural playthrough without prepared flags.

## Regression pass 5 (start: a48a752305)

### Sinnoh snow (commit a48a752305)

- Battle background: on the maps built from the Snowpoint tileset (Routes 216/217, Acuity
  Lakefront, Lake Acuity, Mt. Coronet outside) every land battle uses the snow background,
  snowy tall grass included; water and Surf keep water/pond.
- New snowy tall grass and jump-into-grass field effects, own palette (Snowpoint grass colours).
- Blizzard back to 64 flakes as in the Sinnoh project (out-of-sprites guard kept); Snowpoint
  City back to WEATHER_SNOW. All other Sinnoh map weathers already matched the project.

### ROM tests

| Test | Setup | Result |
|---|---|---|
| Route 213 stairs save | Walk from (77,5) up to (77,1), START > SAVE, close mGBA | Save file position (77,1) on ROUTE 213 |
| Route 213 stairs load | Reopen with the same .sav, CONTINUE | Player moves down, then up into VALOR LAKEFRONT, then back down the stairs to (77,6). No block |
| Route 213 accesses | Code: warps, connections, heal points | None places the player on (77,1); VALOR LAKEFRONT arrives on (77,0) |
| Lake Acuity Surf battle | LAPRAS with SURF, Hoenn badge 5, face the lake at (34,13), SURF, move | Wild PSYDUCK, pond background (water pads) |
| Route 217 house | Enter and leave HOUSE 1 four times with the blizzard | Weather and flakes come back every time; no black screen |
| Route 217 ↔ Acuity Lakefront | Cross the north edge three times each way | Heavy snow ↔ darker blizzard, no freeze |
| Route 217 ↔ Route 216 | Cross the south edge three times each way | Same; no freeze |
| Snow battle | Grass on Route 217 (23,3) | Wild SNOVER, snow background |
| Snowy grass | Route 216 (3,12) | Snowy grass sprite over the player, not green grass |
| WALLY at home | VAR_SE_WALLY_QUEST 3, Verdanturf Wanda's house | WALLY present, new home line |
| WALLY's father | VAR_SE_WALLY_QUEST 1, Petalburg | Letter line instead of "he can't go far" |
| STEVEN at home | VAR_SE_STEVEN_QUEST 3, Mossdeep | STEVEN present, new line, old letter gone |

### Hoenn: the 326 unchanged Emerald maps

All 326 rows that said "vanilla" were read: every text together with the script that shows
it, the object's hide flag and the flag/var conditions of each branch. 325 maps are
byte-identical to pokeemerald-expansion 1.17.2 (scripts.inc and map.json);
LittlerootTown_BrendansHouse_1F only has NORMAN's added line. Texts were checked for
contradictions with the four-region story, missing hints, broken services and real
duplicates.

Fixed (continuity between regions):
- **WALLY.** His quest ends in SINNOH with "I'm going home to VERDANTURF", but he never
  appeared there, and his father in PETALBURG still said he "can't go somewhere far away
  by himself". Now:
  - his parents react to his letters (stages 1–2) and to his return (stage 3);
  - his uncle and aunt in VERDANTURF do the same;
  - WALLY himself is back in Wanda's house at stage 3.
- **STEVEN.** His quest ends with "I'll go back to my home in MOSSDEEP. Come visit". The
  house stayed empty with his old letter ("I don't plan to return home for some time").
  At stage 3 he is home with a new line, and the letter and note are removed.

Read and kept as they are: Frontier facilities, lounges and Scott (self-contained post-game);
Magma/Aqua hideouts and story scenes; gyms, marts, Pokémon Centers and Union/Cable rooms;
Trick House; Secret Base layouts; the Pokémon League 1F guard (it checks BADGE06 only, as in
Emerald; the earlier badges cannot be skipped); Lanette's PC e-mail from BILL (fits the
KANTO content). Hoenn row counts: 515 complete, 12 unreachable, 0 vanilla.

### Branches

origin/master is the only branch with work that is not elsewhere:
- integrated (no commits outside master): audit/pulido-integral-2026-11, cambios-oier,
  cambios-oier-tilesets, upcoming;
- upstream only: all-contributors/add-Blackforest92 (2 bot commits),
  upcoming-decap (30 pokeemerald-expansion commits).

### Still pending

- First League wins played in battle through to the end (blind battles did not finish).
- Mart music on entering and leaving.
- A natural playthrough without prepared flags.
- Loading a save from an older version (none available).

## Regression pass 6: one save from Hoenn to Sinnoh (start: 9c99f97fd2)

Played in mGBA with normal controls. The chain uses one save file. It went from the HOENN
LEAGUE through the JOHTO, SINNOH and KANTO LEAGUES, with every ticket, ship and hint in
between. Each step was saved in-game and continued from the .sav.

### Prepared states (test-only builds; the delivered ROM has none of this)

| Before | Prepared | Left to the game |
|---|---|---|
| Hoenn Champion | New game placed in the Champion's room (6,12). Prepared: Hoenn badges 1–8, Hoenn gyms and Elite Four beaten, VAR_ELITE_4_STATE 4, main Hoenn story vars, visited flags. Team: Mewtwo Lv100 (Moonblast/Psychic/Flamethrower/Surf, Lum Berry), Pidgeot (Fly), Gyarados | Battle, HoF record, credits, save, respawn, all later scenes |
| Littleroot after the HoF | Continue hook hid the truck-intro objects the skipped intro would have hidden (Vigoroths, rival's mother and sibling, trucks) | Norman, Mom, TV, Birch scenes |
| Johto Champion | Continue hook on save 04: Johto badges 1–8, Indigo Elite Four beaten, Johto visited flags, warp to the Champion's room (6,19) | Same as above |
| Sinnoh Champion | Continue hook on save 11: Sinnoh badges 1–8, FLAG_SN_ENTERED_ELITE_FOUR, heal, warp to Cynthia's room (6,11), Mewtwo stats 999 and Earthquake (Milotic's Mirror Coat) | Same |
| Kanto rematch | Continue hook on save 12: Kanto badges 9–16, FLAG_SE_KANTO_COMPLETE, Indigo Elite Four beaten, warp to the Champion's room | Same |
| Walk to Bill | Continue hook on save 08: moved in front of the Sea Cottage (51,5); no flag changed | Bill and the pass |

### Chain played (saves kept as 01–14)

| # | Save | What happened in game |
|---|---|---|
| 01 | Hoenn HoF | STEVEN beaten → HoF → credits → title. CONTINUE: Littleroot, player's room 2F |
| 02 | Littleroot | NORMAN gives the S.S. TICKET and says to come to the GYM; Mom; Lati TV; BIRCH National Dex upgrade |
| 03 | Petalburg | Fly; NORMAN gives the JOHTO TICKET, then TM42 (a prep artifact: the TM is normally earned in the gym battle) |
| 04 | Olivine | Slateport harbor offers OLIVINE only. S.S. TIDAL voyage, arrival with JASMINE's welcome |
| 05 | Johto HoF | LANCE beaten → HoF → **NEW BARK** (fixed, see below). CONTINUE from the HoF save: New Bark |
| 06 | Elm's lab | ELM: MAGNET TRAIN PASS and BIRCH's message; bag holds S.S. TICKET, JOHTO TICKET, PASS. Saved in the lab, CONTINUE: in the lab (fixed, see below) |
| 07 | Birch's lab | Olivine port → SLATEPORT → Littleroot: BIRCH gives the CANALAVE TICKET (then the Johto starters offer) |
| 08 | Vermilion | Slateport harbor now offers OLIVINE / VERMILION / CANALAVE. S.S. AQUA → VERMILION: OAK's welcome, Kanto starter, BILL hint, PALLET hint |
| 09 | Sea Cottage | BILL gives the RAINBOW PASS |
| 10 | One Island | Fly to Vermilion. The dock crew checks the RAINBOW PASS and the SEAGALLOP goes to ONE ISLAND, back to VERMILION and to ONE ISLAND again |
| 11 | Canalave | Seagallop to Vermilion. S.S. AQUA sailor → CANALAVE; welcome and SANDGEM hint |
| 12 | Sinnoh HoF | CYNTHIA beaten → HoF → SANDGEM (fixed). CONTINUE: Sandgem |
| 13 | Kanto HoF | LANCE rematch → HoF → PALLET. CONTINUE: Pallet |
| 14 | Oak's lab | OAK gives a Sinnoh starter and, for four regions, the SHINY CHARM |

### Fixed

- **Every League after Hoenn sent the player to PALLET TOWN.** The Hall of Fame code
  (hall_of_fame_frlg.c, shared by the Johto, Kanto and Sinnoh Leagues) still had
  SuperFireRed's hard-coded warp to Pallet. It ignored the respawn that the League scripts
  set:
  - after the first JOHTO win the player landed in KANTO before reaching it;
  - after SINNOH the player was sent across the world to PALLET;
  - the HoF save also continued at PALLET.

  Now both the warp and the continue use the respawn the League script set:
  - New Bark after Johto (ROM: New Bark, and CONTINUE from the HoF save, New Bark);
  - Pallet after the Kanto rematch (ROM: Pallet);
  - Sandgem after Sinnoh (ROM: Sandgem, and CONTINUE, Sandgem).
- **After those Leagues, the next save anywhere continued back at the respawn town.**
  These HoFs warp without a reset, so the continue-warp status was never cleared.
  - Example: Johto HoF, enter Elm's lab, save, CONTINUE → New Bark instead of the lab.
  - The status is now cleared when the player is warped home. The HoF save keeps it, so a
    reset right after the HoF still starts at the respawn.
  - ROM: same steps, CONTINUE → Elm's lab.

### Music (final code)

The mart and its town were recorded through a null audio sink: 7 s outside, enter, 7 s
inside, leave, 7 s outside. Spectral fingerprints of the segments, where lower means more
alike:

| Mart | outside vs inside | outside before vs after | inside vs the other marts |
|---|---|---|---|
| Petalburg (Hoenn) | 0.34 | 0.08 | ≤ 0.02 |
| Cherrygrove (Johto) | 0.45 | 0.12 | ≤ 0.02 |
| Vermilion (Kanto) | 0.48 | 0.24 | ≤ 0.02 |
| Four Island (Sevii) | 0.35 | 0.17 | ≤ 0.02 |
| Sandgem (Sinnoh) | 0.16 | 0.09 | ≤ 0.02 |

All five play the same mart track inside, and the town track returns on leaving.

### Saves

- Every step above was saved in game, mGBA was closed, and CONTINUE was used. Position and
  unlocks were kept: key items, harbor menus, the Seagallop and the HoF records.
- No .sav from an older public version exists, so compatibility with older saves stays
  **pending**.
- Note for testers: saves 06–11 were made before the continue fix and still carry the stale
  continue warp.

### Still open

- No known progress blocker on the chain above.
- Not played naturally: the Elite Four rooms before each Champion (prepared), and the walks
  between distant towns (Fly or the Sea Cottage warp).
- The Mewtwo follower can stand in one-tile corridors. Here that only happened with
  prepared objects (the truck-intro Vigoroths).

## Map-by-map branch audit (Johto, Kanto, Sinnoh)

Each map was traced from its objects, signs, trainers and transition/coord events through local and shared scripts. Every branch was checked for its condition, what sets it, and what the speaker knows at that point (first visit, return, rematch, quest in progress, save/load, regional travel order).

Status: **complete** = all reachable branches reviewed; **no events** = no visible event in any state; **unreachable** = no warp reaches it in this game. The two Sinnoh pockets (Route 210 North, Route 213) were opened by the owner's map edit and validated in ROM (passes 4 and 5); nothing is pending.

ROM tests run: Goldenrod Dept. Store clerk, Goldenrod Radio Tower lottery, Celestic Town Surf, Rocket Hideout B4F barrier, Route 213 footstep house.

| Region | complete | no events | unreachable / not built | pending | vanilla (not re-read) |
|---|---|---|---|---|---|
| Hoenn | 515 | – | 12 | 0 | 0 |
| Johto | 205 | 35 | 2 (not built) | 0 | – |
| Kanto and Sevii | 307 | 78 | 25 | 0 | – |
| Sinnoh | 328 | 71 | 2 | 0 | – |

### Johto

| Map | Status | Notes |
|---|---|---|
| AzaleaTown_Gym_hns | complete |  |
| AzaleaTown_House1_hns | complete |  |
| AzaleaTown_KurtsHouse_hns | complete | wall clock sign shares Hoenn clock script (SET_WALL_CLOCK always set): only shows clock |
| AzaleaTown_Mart_hns | complete |  |
| AzaleaTown_PokemonCenter_hns | complete |  |
| AzaleaTown_hns | complete |  |
| BellchimeTrail_hns | complete |  |
| BlackthornCity_Gym_hns | complete |  |
| BlackthornCity_House1_hns | complete |  |
| BlackthornCity_House2_hns | complete |  |
| BlackthornCity_House3_hns | complete | MOVE DELETER and MOVE RELEARNER were text stubs -> wired to real services (HEART SCALE) |
| BlackthornCity_Mart_hns | complete |  |
| BlackthornCity_PokemonCenter_hns | complete |  |
| BlackthornCity_hns | complete | gym boy congratulated you on beating CLAIR before the battle -> badge branch |
| BurnedTower_1F_hns | complete |  |
| BurnedTower_B1F_hns | complete | beasts-release scene on first visit |
| CherrygroveCity_House1_hns | complete |  |
| CherrygroveCity_House2_hns | no events | only object hidden by state flag (guide gent) |
| CherrygroveCity_House3_hns | complete |  |
| CherrygroveCity_Mart_hns | complete |  |
| CherrygroveCity_PokemonCenter_hns | complete |  |
| CherrygroveCity_hns | complete |  |
| CianwoodCity_hns | complete |  |
| CianwoodGym_hns | complete |  |
| CianwoodHouse1_hns | complete |  |
| CianwoodHouse2_hns | complete |  |
| CianwoodHouse3_hns | complete |  |
| CianwoodPokecenter_hns | complete |  |
| CianwoodShop_hns | complete |  |
| CliffEdgeCave_hns | complete |  |
| CliffEdgeGate_hns | complete |  |
| DarkCave_NorthSide_hns | complete |  |
| DarkCave_SouthSide_hns | complete |  |
| DragonsDen_Cavern_hns | complete |  |
| DragonsDen_Entrance_hns | no events |  |
| DragonsDen_Shrine_hns | complete |  |
| EcruteakCity_Gym_hns | complete | Morty Rainbow Wing branch read |
| EcruteakCity_House1_hns | complete |  |
| EcruteakCity_House2_hns | complete |  |
| EcruteakCity_Mart_hns | complete |  |
| EcruteakCity_PokemonCenter_hns | complete | radio-signal line now depends on Rocket quest step 1 |
| EcruteakCity_SageOffice1_hns | complete |  |
| EcruteakCity_SageOffice2_hns | complete |  |
| EcruteakCity_Theater_hns | complete |  |
| EcruteakCity_hns | complete |  |
| EmbeddedTower_hns | no events | RAYQUAZA object hidden (it lives in HOENN) |
| Gate_AzaleaTown_IlexForest_hns | complete |  |
| Gate_EcruteakCity_Route38_hns | complete |  |
| Gate_EcruteakCity_Route42_hns | complete |  |
| Gate_GoldenrodCity_Route35_hns | complete | Randy asked you to deliver a POKéMON (no follow-up in game) -> reworded |
| Gate_IlexForest_Route34_hns | complete |  |
| Gate_MahoganyTown_Route43_hns | complete |  |
| Gate_NationalPark_hns | complete | bug contest flow read |
| Gate_Route29_Route46_hns | complete |  |
| Gate_Route31_VioletCity_hns | complete |  |
| Gate_Route40_hns | no events |  |
| Gate_Route43_hns | no events | Rocket toll gate objects hidden by state flags |
| Gate_RuinsOfAlph_Route32_hns | complete |  |
| Gate_RuinsOfAlph_Route36_hns | complete |  |
| GoldenrodCity_BikeShop_hns | complete |  |
| GoldenrodCity_BillsHouse_hns | complete |  |
| GoldenrodCity_DepartmentStoreBasement_hns | complete |  |
| GoldenrodCity_DepartmentStoreElevator_hns | complete | floor panel sign had no script (showed engine test message) -> panel text |
| GoldenrodCity_DepartmentStore_1F_hns | complete |  |
| GoldenrodCity_DepartmentStore_2F_hns | complete |  |
| GoldenrodCity_DepartmentStore_3F_hns | complete |  |
| GoldenrodCity_DepartmentStore_4F_hns | complete |  |
| GoldenrodCity_DepartmentStore_5F_hns | complete | TM lady only said 'Oh, your POKéMON…' while others say she gives TMs -> gives RETURN/FRUSTRATION by friendship (new flag 0x32F5) |
| GoldenrodCity_DepartmentStore_6F_hns | complete | trade NPC stub showed 'That isn't a [empty]' -> text |
| GoldenrodCity_DepartmentStore_7F_hns | complete |  |
| GoldenrodCity_FlowerShop_hns | complete |  |
| GoldenrodCity_GameCorner_hns | complete | prize/coin checks used the KANTO coin-case flag; all Game Corner checks now accept the COIN CASE item |
| GoldenrodCity_Gym_hns | complete | statue said GOLDENROD TOWN -> CITY |
| GoldenrodCity_House1_hns | complete | NAME RATER was a text stub -> wired to the real name rater script |
| GoldenrodCity_House2_hns | complete | MOVE DELETER asked yes/no with no service -> wired to the real move deleter |
| GoldenrodCity_House3_hns | complete |  |
| GoldenrodCity_PokemonCenter_hns | complete |  |
| GoldenrodCity_RadioTower_1F_hns | complete | LOTTERY clerk was a stub -> real daily lottery (own intro text; clerk object moved to local id 2 so the animation targets him) |
| GoldenrodCity_RadioTower_2F_hns | complete | BUENA asked for a password with no system -> text says the show is on a break |
| GoldenrodCity_RadioTower_3F_hns | complete | 'about 400 kinds' -> over a thousand (matches Route 35 gate) |
| GoldenrodCity_RadioTower_4F_hns | complete |  |
| GoldenrodCity_RadioTower_5F_hns | complete | Archer step 3 battle/reward read |
| GoldenrodCity_TrainStation_hns | complete |  |
| GoldenrodCity_UndergroundEntrance_hns | complete |  |
| GoldenrodCity_UndergroundStorage_hns | complete | Ariana step 2 |
| GoldenrodCity_UndergroundSwitches_hns | complete |  |
| GoldenrodCity_UndergroundTunnel_hns | complete | HAIRCUT BROTHERS offered a paid service with no script -> fully booked text |
| GoldenrodCity_hns | complete | cooltrainer talked about 'that man in black' before any Rocket appeared -> rumor line at quest step 0 |
| IcePath_1F_hns | complete |  |
| IcePath_B1F_hns | complete |  |
| IcePath_B2F_hns | complete |  |
| IcePath_B3F_hns | complete |  |
| IcePath_B4F_hns | complete | Reached from B2F (16,15) and B3F (14,8); both return warps lead back. NEVERMELTICE ball, PROTEIN and CARBOS hidden items, 10 smashable rocks (both warps connect without Rock Smash). ROM-tested: B2F→B4F→B2F and B3F→B4F→B3F. Earlier "unreachable" came from a reference search that missed these warps. |
| IlexForest_hns | complete |  |
| LakeOfRageLowTide_hns | no events |  |
| LakeOfRage_House1_hns | complete | guru promised power but gave nothing -> now gives TM HIDDEN POWER once (flag 0x32F6, bag-full check) |
| LakeOfRage_House2_hns | complete |  |
| LakeOfRage_hns | complete | red GYARADOS object visible while Lois says it is gone -> hidden on transition; Petrel step 1 read |
| MahoganyTown_Gym_hns | complete |  |
| MahoganyTown_House1_hns | complete |  |
| MahoganyTown_PokemonCenter_hns | complete |  |
| MahoganyTown_Shop_hns | complete |  |
| Mahoganytown_hns | complete | RAGECANDYBAR merchant asked 'Want one?' with no sale -> real yes/no purchase (300, money and bag checks) |
| MtMortar_1F_North_hns | complete |  |
| MtMortar_1F_South_hns | no events |  |
| MtMortar_2F_hns | complete |  |
| MtMortar_B1F_hns | complete | Kiyo challenged to a battle that never happens -> text now postpones it |
| MtSilver_1F_ItemRoom_hns | no events |  |
| MtSilver_1F_MoltresRoom_hns | no events | Reached from MtSilver_1F_WaterfallRoom (13,4), across water (needs SURF). MOLTRES is hidden by the Johto state (`FLAG_J_HIDE_MOLTRES`); Kanto keeps its MOLTRES on Mt. Ember. Code only, not ROM-tested. Earlier "unreachable" was the same search error. |
| MtSilver_1F_WaterfallRoom_hns | no events |  |
| MtSilver_2F_hns | no events |  |
| MtSilver_3F_hns | complete |  |
| MtSilver_MountainSide_hns | no events |  |
| MtSilver_Outside_hns | complete |  |
| MtSilver_PokemonCenter_hns | complete |  |
| MtSilver_Snow_hns | no events |  |
| MtSilver_SummitDay_hns | complete |  |
| NationalPark_BugContest_hns | complete | contest flow via data/scripts/bug_contest.inc |
| NationalPark_Normal_hns | complete | Jack '92 kinds of TMs' -> 50 (game has 50) |
| NewBarkTown_House1_hns | complete |  |
| NewBarkTown_House2_hns | complete |  |
| NewBarkTown_Lab_hns | complete |  |
| NewBarkTown_PlayersHouse_1F_hns | complete | ORO's mom said he had left while he waits outside (state 0) -> branch |
| NewBarkTown_PlayersHouse_2F_hns | complete |  |
| NewBarkTown_hns | complete |  |
| OlivineCity_Cafe_hns | complete |  |
| OlivineCity_Gym_hns | complete | Jasmine badge/SILVER WING/after-league read |
| OlivineCity_House1_hns | complete |  |
| OlivineCity_House2_hns | complete |  |
| OlivineCity_House3_hns | complete |  |
| OlivineCity_Lighthouse_hns | complete |  |
| OlivineCity_Mart_hns | complete |  |
| OlivineCity_PokemonCenter_hns | complete |  |
| OlivineCity_PortInside_hns | complete | arrival scene + ship menu |
| OlivineCity_PortOutside_hns | complete |  |
| OlivineCity_hns | complete |  |
| ReceptionGate_hns | complete | edited by the user; read only |
| RocketHideout_B1F_hns | complete |  |
| RocketHideout_B2F_hns | complete |  |
| RocketHideout_B3F_hns | complete | Archer+Ariana step 4 double battle, LARVITAR reward (party/PC full check) |
| Route26North_hns | complete |  |
| Route26_House1_hns | complete |  |
| Route26_House2_hns | complete |  |
| Route26_hns | complete |  |
| Route27_House_hns | complete |  |
| Route27_hns | complete |  |
| Route28_House_hns | complete |  |
| Route28_hns | complete |  |
| Route29_hns | complete |  |
| Route30_House_hns | complete |  |
| Route30_MrPokemonsHouse_hns | complete |  |
| Route30_hns | complete |  |
| Route31_hns | complete |  |
| Route32_PokemonCenter_hns | complete |  |
| Route32_hns | complete | ROAR man said 'NOW TAKE THIS!' and gave nothing -> TM ROAR once (flag 0x32F7); Peter assumed the VIOLET badge -> generic intro |
| Route33_hns | complete |  |
| Route34_DayCare_hns | complete |  |
| Route34_hns | complete | day-care man egg branches read |
| Route35_hns | complete |  |
| Route36_hns | complete |  |
| Route37_hns | complete |  |
| Route38_hns | complete | Olivia branches on MOOMOO quest |
| Route39_Barn_hns | complete | MOOMOO feeding 0..7 |
| Route39_FarmHouse_hns | complete | wife gives LEFTOVERS then MOOMOO MILK x6 (bag-full checks), states 7/9/8 |
| Route39_hns | complete |  |
| Route40_hns | complete |  |
| Route41_hns | complete |  |
| Route42_hns | complete |  |
| Route43_hns | complete |  |
| Route44_hns | complete |  |
| Route45_hns | complete |  |
| Route46_hns | complete |  |
| Route47_hns | complete |  |
| Route48_hns | no events | wild POKEMON objects only |
| RuinsOfAlph_B1F_hns | complete |  |
| RuinsOfAlph_Lab_hns | complete | fossil revival states 0/1/2 read |
| RuinsOfAlph_Outside_hns | complete | STEVEN quest step 0->1 |
| RuinsOfAlph_PuzzleAndRewardChambers_hns | complete |  |
| RuinsOfAlph_WordsRoom1_hns | no events |  |
| RuinsOfAlph_WordsRoom2_hns | no events |  |
| RuinsOfAlph_WordsRoom3_hns | no events |  |
| RuinsOfAlph_WordsRoom4_hns | no events |  |
| SSAqua_1F_hns | complete | cruise states 0..3 and 4 destinations |
| SSAqua_B1F_hns | complete |  |
| SSAqua_CaptainsRoom_hns | complete |  |
| SSAqua_PlayersRoom_hns | complete |  |
| SSAqua_RoomNE_hns | complete |  |
| SSAqua_RoomNNE_hns | complete |  |
| SSAqua_RoomNW_hns | complete |  |
| SSAqua_RoomSE_hns | complete |  |
| SSAqua_RoomSSE_hns | complete |  |
| SSAqua_RoomSSW_hns | complete |  |
| SSAqua_RoomSW_hns | complete |  |
| SafariZoneGate_PokemonCenter_hns | complete | starter-trio gifts could give 1-2 of 3 and later repeat -> room for 3 checked first (new special ScriptHasRoomForThreeMons; also fixes the 4 other trio maps) |
| SafariZoneGate_SafariZoneEntrance_hns | complete | safari fee/ball/box-full and early exit read; blender signs |
| SafariZoneGate_hns | complete | vitamin guru is a real mart |
| SafariZone_Enterance_hns | no events |  |
| SafariZone_Low_Left_hns | no events |  |
| SafariZone_Low_Mid_hns | complete |  |
| SafariZone_Low_Right_hns | no events |  |
| SafariZone_Top_Left_hns | no events |  |
| SafariZone_Top_Mid_hns | no events |  |
| SafariZone_Top_Right_hns | complete |  |
| SlowpokeWell_B1F_hns | complete | Proton step 0 battle/reward |
| SlowpokeWell_B2F_hns | complete |  |
| SproutTower_1F_hns | complete | sage promised an HM at the top -> elder's test |
| SproutTower_2F_hns | complete |  |
| SproutTower_3F_hns | complete | ELDER LI announced a battle that never happens -> he sees the CHAMPION's bond; Neal no longer mentions an HM |
| TestMap1_hns | not built | leftover folder with no map.json and not in map_groups.json; not a game map |
| TestMap2_hns | not built | leftover folder with no map.json and not in map_groups.json; not a game map |
| TinTower_1F_hns | complete |  |
| TinTower_2F_hns | complete |  |
| TinTower_3F_hns | complete |  |
| TinTower_4F_hns | complete |  |
| TinTower_5F_hns | no events |  |
| TinTower_6F_hns | no events |  |
| TinTower_7F_hns | complete |  |
| TinTower_8F_hns | complete |  |
| TinTower_9F_hns | complete |  |
| TinTower_RoofDay_hns | complete | HO-OH |
| TohjoFalls_Cavern_hns | no events |  |
| TohjoFalls_GiovanniRoom_hns | complete |  |
| UnionCave_1F_hns | complete |  |
| UnionCave_B1F_hns | complete |  |
| UnionCave_B2F_hns | complete |  |
| VictoryRoadKanto_1F_hns | no events |  |
| VictoryRoadKanto_B1F_hns | no events |  |
| VictoryRoadKanto_B2F_hns | no events |  |
| VioletCity_Gym_hns | complete |  |
| VioletCity_House1_hns | complete |  |
| VioletCity_House2_hns | complete |  |
| VioletCity_Mart_hns | complete |  |
| VioletCity_PokemonCenter_hns | complete |  |
| VioletCity_TrainerSchool_hns | complete |  |
| VioletCity_hns | complete |  |
| WhirlIslands_1F_hns | no events |  |
| WhirlIslands_B1F_Inner_hns | no events |  |
| WhirlIslands_B1F_hns | no events |  |
| WhirlIslands_B2F_hns | no events |  |
| WhirlIslands_B3F_hns | no events |  |
| WhirlIslands_Descent_hns | no events |  |
| WhirlIslands_LugiaChamber_hns | complete | LUGIA |

### Kanto

| Map | Status | Notes |
|---|---|---|
| BattleColosseum_2P_Frlg | complete |  |
| BattleColosseum_4P_Frlg | complete |  |
| BirthIsland_Exterior_Frlg | complete |  |
| BirthIsland_Harbor_Frlg | complete |  |
| CeladonCity_Condominiums_1F_Frlg | complete |  |
| CeladonCity_Condominiums_2F_Frlg | complete |  |
| CeladonCity_Condominiums_3F_Frlg | complete |  |
| CeladonCity_Condominiums_RoofRoom_Frlg | complete |  |
| CeladonCity_Condominiums_Roof_Frlg | complete |  |
| CeladonCity_DepartmentStore_1F_Frlg | complete |  |
| CeladonCity_DepartmentStore_2F_Frlg | complete |  |
| CeladonCity_DepartmentStore_3F_Frlg | complete |  |
| CeladonCity_DepartmentStore_4F_Frlg | complete |  |
| CeladonCity_DepartmentStore_5F_Frlg | complete |  |
| CeladonCity_DepartmentStore_Elevator_Frlg | complete |  |
| CeladonCity_DepartmentStore_Roof_Frlg | complete |  |
| CeladonCity_Frlg | complete | Woman: 'new GAME CORNER' -> fixed |
| CeladonCity_GameCorner_Frlg | complete |  |
| CeladonCity_GameCorner_PrizeRoom_Frlg | complete |  |
| CeladonCity_Gym_Frlg | complete |  |
| CeladonCity_Hotel_Frlg | complete |  |
| CeladonCity_House1_Frlg | complete |  |
| CeladonCity_PokemonCenter_1F_Frlg | complete |  |
| CeladonCity_PokemonCenter_2F_Frlg | complete |  |
| CeladonCity_Restaurant_Frlg | complete |  |
| CeruleanCave_1F_Frlg | no events |  |
| CeruleanCave_2F_Frlg | complete |  |
| CeruleanCave_B1F_Frlg | complete |  |
| CeruleanCity_BikeShop_Frlg | complete |  |
| CeruleanCity_Frlg | complete |  |
| CeruleanCity_Gym_Frlg | complete |  |
| CeruleanCity_House1_Frlg | complete |  |
| CeruleanCity_House2_Frlg | complete |  |
| CeruleanCity_House3_Frlg | complete |  |
| CeruleanCity_House4_Frlg | complete |  |
| CeruleanCity_House5_Frlg | complete |  |
| CeruleanCity_Mart_Frlg | complete |  |
| CeruleanCity_PokemonCenter_1F_Frlg | complete |  |
| CeruleanCity_PokemonCenter_2F_Frlg | no events |  |
| CinnabarIsland_Frlg | complete | Bill Sevii scenes unreachable (VAR_MAP_SCENE_CINNABAR_ISLAND=4, setters to 1 none) |
| CinnabarIsland_Gym_Frlg | complete |  |
| CinnabarIsland_Mart_Frlg | complete |  |
| CinnabarIsland_PokemonCenter_1F_Frlg | complete | cooltrainer 'gym locked, key in mansion' contradicted unlocked gym -> fixed; Bill hidden (flag only cleared in unreachable scene) |
| CinnabarIsland_PokemonCenter_2F_Frlg | no events |  |
| CinnabarIsland_PokemonLab_Entrance_Frlg | complete |  |
| CinnabarIsland_PokemonLab_ExperimentRoom_Frlg | complete |  |
| CinnabarIsland_PokemonLab_Lounge_Frlg | complete |  |
| CinnabarIsland_PokemonLab_ResearchRoom_Frlg | complete | 'Eevee three kinds' -> fixed |
| DiglettsCave_B1F_Frlg | complete |  |
| DiglettsCave_NorthEntrance_Frlg | complete |  |
| DiglettsCave_SouthEntrance_Frlg | complete |  |
| FiveIsland_Frlg | complete | quest<5 showed thug texts while warehouse empty -> three-state branches |
| FiveIsland_Harbor_Frlg | complete |  |
| FiveIsland_House1_Frlg | complete |  |
| FiveIsland_House2_Frlg | complete | quest<5 branch added |
| FiveIsland_LostCave_Entrance_Frlg | no events |  |
| FiveIsland_LostCave_Room10_Frlg | complete |  |
| FiveIsland_LostCave_Room11_Frlg | no events |  |
| FiveIsland_LostCave_Room12_Frlg | no events |  |
| FiveIsland_LostCave_Room13_Frlg | no events |  |
| FiveIsland_LostCave_Room14_Frlg | no events |  |
| FiveIsland_LostCave_Room1_Frlg | complete |  |
| FiveIsland_LostCave_Room2_Frlg | no events |  |
| FiveIsland_LostCave_Room3_Frlg | no events |  |
| FiveIsland_LostCave_Room4_Frlg | complete |  |
| FiveIsland_LostCave_Room5_Frlg | no events |  |
| FiveIsland_LostCave_Room6_Frlg | no events |  |
| FiveIsland_LostCave_Room7_Frlg | no events |  |
| FiveIsland_LostCave_Room8_Frlg | no events |  |
| FiveIsland_LostCave_Room9_Frlg | no events |  |
| FiveIsland_Meadow_Frlg | complete |  |
| FiveIsland_MemorialPillar_Frlg | complete |  |
| FiveIsland_PokemonCenter_1F_Frlg | complete |  |
| FiveIsland_PokemonCenter_2F_Frlg | no events |  |
| FiveIsland_ResortGorgeous_Frlg | complete |  |
| FiveIsland_ResortGorgeous_House_Frlg | complete |  |
| FiveIsland_RocketWarehouse_Frlg | complete | quest step 5 battles + reward branch read |
| FiveIsland_WaterLabyrinth_Frlg | complete |  |
| FourIsland_Frlg | complete | old woman 'LORELEI has gone back' (FRLG E4 return) and doll girl -> fixed |
| FourIsland_Harbor_Frlg | complete |  |
| FourIsland_House1_Frlg | complete |  |
| FourIsland_House2_Frlg | complete | typo SITCKERS fixed |
| FourIsland_IcefallCave_1F_Frlg | complete |  |
| FourIsland_IcefallCave_B1F_Frlg | no events |  |
| FourIsland_IcefallCave_Back_Frlg | complete |  |
| FourIsland_IcefallCave_Entrance_Frlg | no events |  |
| FourIsland_LoreleisHouse_Frlg | complete | quest-5 / first / repeat branches |
| FourIsland_Mart_Frlg | complete |  |
| FourIsland_PokemonCenter_1F_Frlg | complete |  |
| FourIsland_PokemonCenter_2F_Frlg | no events |  |
| FourIsland_PokemonDayCare_Frlg | complete |  |
| FuchsiaCity_Frlg | complete |  |
| FuchsiaCity_Gym_Frlg | complete | Janine intro said 'My father, JANINE' -> KOGA |
| FuchsiaCity_House1_Frlg | complete |  |
| FuchsiaCity_House2_Frlg | complete |  |
| FuchsiaCity_House3_Frlg | complete |  |
| FuchsiaCity_Mart_Frlg | complete |  |
| FuchsiaCity_PokemonCenter_1F_Frlg | complete |  |
| FuchsiaCity_PokemonCenter_2F_Frlg | no events |  |
| FuchsiaCity_SafariZone_Entrance_Frlg | complete |  |
| FuchsiaCity_SafariZone_Office_Frlg | complete |  |
| FuchsiaCity_WardensHouse_Frlg | complete |  |
| IndigoPlateau_Exterior_Frlg | complete |  |
| IndigoPlateau_PokemonCenter_1F_Frlg | complete |  |
| IndigoPlateau_PokemonCenter_2F_Frlg | no events |  |
| LavenderTown_Frlg | complete |  |
| LavenderTown_House1_Frlg | complete | 'ghost is gone' contradicted spirit quest -> branch on VAR_SE_SPIRIT_QUEST |
| LavenderTown_House2_Frlg | complete |  |
| LavenderTown_Mart_Frlg | complete |  |
| LavenderTown_PokemonCenter_1F_Frlg | complete |  |
| LavenderTown_PokemonCenter_2F_Frlg | no events |  |
| LavenderTown_VolunteerPokemonHouse_Frlg | complete | spirit quest states 0/1-3/4/5 read |
| MtEmber_Exterior_Frlg | complete | Rocket password scene needs scene var 1, only set inside unreachable Celio scene |
| MtEmber_RubyPath_1F_Frlg | no events |  |
| MtEmber_RubyPath_B1F_Frlg | no events |  |
| MtEmber_RubyPath_B1F_Stairs_Frlg | no events |  |
| MtEmber_RubyPath_B2F_Frlg | no events |  |
| MtEmber_RubyPath_B2F_Stairs_Frlg | no events |  |
| MtEmber_RubyPath_B3F_Frlg | no events |  |
| MtEmber_RubyPath_B4F_Frlg | no events |  |
| MtEmber_RubyPath_B5F_Frlg | complete |  |
| MtEmber_SummitPath_1F_Frlg | no events |  |
| MtEmber_SummitPath_2F_Frlg | no events |  |
| MtEmber_SummitPath_3F_Frlg | no events |  |
| MtEmber_Summit_Frlg | complete |  |
| MtMoon_1F_Frlg | complete | Kent intro 'suspicious men are in the cave' -> fixed |
| MtMoon_B1F_Frlg | no events |  |
| MtMoon_B2F_Frlg | complete |  |
| NavelRock_1F_Frlg | no events |  |
| NavelRock_B1F_Frlg | no events |  |
| NavelRock_BasePath_B10F_Frlg | no events |  |
| NavelRock_BasePath_B11F_Frlg | no events |  |
| NavelRock_BasePath_B1F_Frlg | no events |  |
| NavelRock_BasePath_B2F_Frlg | no events |  |
| NavelRock_BasePath_B3F_Frlg | no events |  |
| NavelRock_BasePath_B4F_Frlg | no events |  |
| NavelRock_BasePath_B5F_Frlg | no events |  |
| NavelRock_BasePath_B6F_Frlg | no events |  |
| NavelRock_BasePath_B7F_Frlg | no events |  |
| NavelRock_BasePath_B8F_Frlg | no events |  |
| NavelRock_BasePath_B9F_Frlg | no events |  |
| NavelRock_Base_Frlg | complete |  |
| NavelRock_Exterior_Frlg | complete |  |
| NavelRock_Fork_Frlg | no events |  |
| NavelRock_Harbor_Frlg | complete |  |
| NavelRock_SummitPath_2F_Frlg | no events |  |
| NavelRock_SummitPath_3F_Frlg | no events |  |
| NavelRock_SummitPath_4F_Frlg | no events |  |
| NavelRock_SummitPath_5F_Frlg | no events |  |
| NavelRock_Summit_Frlg | complete |  |
| OneIsland_Frlg | complete | first-arrival Bill scene unreachable (harbor var only set to 1 in unreachable Cinnabar scene) |
| OneIsland_Harbor_Frlg | complete |  |
| OneIsland_House1_Frlg | complete |  |
| OneIsland_House2_Frlg | complete |  |
| OneIsland_KindleRoad_EmberSpa_Frlg | complete |  |
| OneIsland_KindleRoad_Frlg | complete |  |
| OneIsland_PokemonCenter_1F_Frlg | complete | Celio state 7 branch reachable; Bill/Ruby/Sapphire branches unreachable; crush girl thanked player for Celio's network -> fixed |
| OneIsland_PokemonCenter_2F_Frlg | no events |  |
| OneIsland_TreasureBeach_Frlg | complete |  |
| PalletTown_Frlg | complete | Oak rating scene (OAK var 2) reachable only after Kanto HoF if National Dex never enabled; functional fallback, noted |
| PalletTown_PlayersHouse_1F_Frlg | complete |  |
| PalletTown_PlayersHouse_2F_Frlg | complete | 'PLAYER played with the NES' in Red's room -> fixed |
| PalletTown_ProfessorOaksLab_Frlg | complete | lab var 9 path; scene 7 only via fallback above; scientist 'radio show soon' -> fixed (HGSS era) |
| PalletTown_RivalsHouse_Frlg | complete |  |
| PewterCity_Frlg | complete | Running Shoes aide appeared after beating Brock (Gym cleared the hide flag) -> removed clearflag in gym |
| PewterCity_Gym_Frlg | complete |  |
| PewterCity_House1_Frlg | complete |  |
| PewterCity_House2_Frlg | complete |  |
| PewterCity_Mart_Frlg | complete |  |
| PewterCity_Museum_1F_Frlg | complete | thief quest states 0-5 read |
| PewterCity_Museum_2F_Frlg | complete |  |
| PewterCity_PokemonCenter_1F_Frlg | complete |  |
| PewterCity_PokemonCenter_2F_Frlg | no events |  |
| PokemonLeague_AgathasRoom_Frlg | complete | first/rematch |
| PokemonLeague_BrunosRoom_Frlg | complete | first/rematch (Koga rematch mentions Janine; rematch needs 16 badges) |
| PokemonLeague_ChampionsRoom_Frlg | complete | first/rematch |
| PokemonLeague_HallOfFame_Frlg | complete | Lance welcomed a 'new CHAMPION' on the rematch too -> rematch line added |
| PokemonLeague_LancesRoom_Frlg | complete |  |
| PokemonLeague_LoreleisRoom_Frlg | complete |  |
| PokemonMansion_1F_Frlg | complete |  |
| PokemonMansion_2F_Frlg | complete |  |
| PokemonMansion_3F_Frlg | complete |  |
| PokemonMansion_B1F_Frlg | complete |  |
| PokemonTower_1F_Frlg | complete | channeler branch after spirit quest |
| PokemonTower_2F_Frlg | complete | Silph Scope mechanic: wild GHOST disguise disabled in C (scope unobtainable); channeler text adapted |
| PokemonTower_3F_Frlg | complete |  |
| PokemonTower_4F_Frlg | complete |  |
| PokemonTower_5F_Frlg | complete |  |
| PokemonTower_6F_Frlg | complete |  |
| PokemonTower_7F_Frlg | complete |  |
| PowerPlant_Frlg | complete |  |
| RockTunnel_1F_Frlg | complete | Oliver: Snorlax detour (Snorlax gone) -> fixed |
| RockTunnel_B1F_Frlg | complete |  |
| RocketHideout_B1F_Frlg | complete | BLOCKER: barrier stayed up forever (its grunt is hidden) -> skipped when misc rockets hidden |
| RocketHideout_B2F_Frlg | complete |  |
| RocketHideout_B3F_Frlg | complete |  |
| RocketHideout_B4F_Frlg | complete | BLOCKER: Giovanni door barrier needs two hidden grunts -> skipped when misc rockets hidden; ROM-tested |
| RocketHideout_Elevator_Frlg | complete |  |
| Route10_Frlg | complete |  |
| Route10_PokemonCenter_1F_Frlg | complete |  |
| Route10_PokemonCenter_2F_Frlg | no events |  |
| Route11_EastEntrance_1F_Frlg | complete |  |
| Route11_EastEntrance_2F_Frlg | complete |  |
| Route11_Frlg | complete |  |
| Route12_FishingHouse_Frlg | complete |  |
| Route12_Frlg | complete |  |
| Route12_NorthEntrance_1F_Frlg | complete |  |
| Route12_NorthEntrance_2F_Frlg | complete |  |
| Route13_Frlg | complete |  |
| Route14_Frlg | complete |  |
| Route15_Frlg | complete |  |
| Route15_WestEntrance_1F_Frlg | complete |  |
| Route15_WestEntrance_2F_Frlg | complete |  |
| Route16_Frlg | complete |  |
| Route16_House_Frlg | complete |  |
| Route16_NorthEntrance_1F_Frlg | complete | CYCLING ROAD gate only accepted the FRLG BICYCLE flag -> HOENN Mach/Acro bike also accepted |
| Route16_NorthEntrance_2F_Frlg | complete |  |
| Route17_Frlg | complete |  |
| Route18_EastEntrance_1F_Frlg | complete | same bike gate fix |
| Route18_EastEntrance_2F_Frlg | complete |  |
| Route18_Frlg | complete |  |
| Route19_Frlg | complete |  |
| Route1_Frlg | complete |  |
| Route20_Frlg | complete |  |
| Route21_North_Frlg | complete |  |
| Route21_South_Frlg | complete |  |
| Route22_Frlg | complete |  |
| Route23_Frlg | complete |  |
| Route24_Frlg | complete | Nugget Bridge promised a prize given by the hidden Rocket grunt -> intro reworded |
| Route25_Frlg | complete |  |
| Route25_SeaCottage_Frlg | complete | Clefairy-Bill hidden (HELPED_BILL set by state); human Bill gives RAINBOW PASS |
| Route2_EastBuilding_Frlg | complete |  |
| Route2_Frlg | complete |  |
| Route2_House_Frlg | complete |  |
| Route2_ViridianForest_NorthEntrance_Frlg | complete |  |
| Route2_ViridianForest_SouthEntrance_Frlg | complete |  |
| Route3_Frlg | complete |  |
| Route4_Frlg | complete | boy praised your BOULDERBADGE even without it -> badge branch |
| Route4_PokemonCenter_1F_Frlg | complete |  |
| Route4_PokemonCenter_2F_Frlg | no events |  |
| Route5_Frlg | complete |  |
| Route5_PokemonDayCare_Frlg | complete |  |
| Route5_SouthEntrance_Frlg | complete |  |
| Route6_Frlg | complete |  |
| Route6_NorthEntrance_Frlg | complete |  |
| Route7_EastEntrance_Frlg | complete |  |
| Route7_Frlg | complete |  |
| Route8_Frlg | complete | Megan: 'Saffron gatekeeper won't let us through' (gates open) -> fixed |
| Route8_WestEntrance_Frlg | complete |  |
| Route9_Frlg | complete |  |
| SSAnne_1F_Corridor_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_1F_Room1_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_1F_Room2_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_1F_Room3_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_1F_Room4_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_1F_Room5_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_1F_Room6_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_1F_Room7_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_2F_Corridor_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_2F_Room1_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_2F_Room2_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_2F_Room3_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_2F_Room4_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_2F_Room5_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_2F_Room6_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_3F_Corridor_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_B1F_Corridor_Frlg | no events |  |
| SSAnne_B1F_Room1_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_B1F_Room2_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_B1F_Room3_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_B1F_Room4_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_B1F_Room5_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_CaptainsOffice_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_Deck_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_Exterior_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SSAnne_Kitchen_Frlg | unreachable | S.S. ANNE has left: VERMILION scene 3 and FLAG_HIDE_SS_ANNE; the pier tiles (22,33)/(23,33) always run the ticket check, which in scene 3 offers the SEAGALLOP or walks the player back up; (24,33) is the sailor; the dock is elevation 3, so it cannot be reached by SURF. ROM: the pier trigger opens the SEAGALLOP ferry. |
| SafariZone_Center_Frlg | complete |  |
| SafariZone_Center_RestHouse_Frlg | complete |  |
| SafariZone_East_Frlg | complete |  |
| SafariZone_East_RestHouse_Frlg | complete |  |
| SafariZone_North_Frlg | complete |  |
| SafariZone_North_RestHouse_Frlg | complete |  |
| SafariZone_SecretHouse_Frlg | complete |  |
| SafariZone_West_Frlg | complete |  |
| SafariZone_West_RestHouse_Frlg | complete |  |
| SaffronCity_CopycatsHouse_1F_Frlg | complete |  |
| SaffronCity_CopycatsHouse_2F_Frlg | complete |  |
| SaffronCity_Dojo_Frlg | complete |  |
| SaffronCity_Frlg | complete | Johto lines: 'zip back home', lost Clefairy doll quest (not in game), 'unused GYM next door' (Dojo active) -> fixed |
| SaffronCity_Gym_Frlg | complete |  |
| SaffronCity_MagnetTrainStation_Frlg | complete |  |
| SaffronCity_Mart_Frlg | complete |  |
| SaffronCity_MrPsychicsHouse_Frlg | complete |  |
| SaffronCity_PokemonCenter_1F_Frlg | complete | 'TEAM ROCKET took off!' -> past tense |
| SaffronCity_PokemonCenter_2F_Frlg | no events |  |
| SeafoamIslands_1F_Frlg | complete |  |
| SeafoamIslands_B1F_Frlg | complete |  |
| SeafoamIslands_B2F_Frlg | complete |  |
| SeafoamIslands_B3F_Frlg | complete |  |
| SeafoamIslands_B4F_Frlg | complete |  |
| SevenIsland_Frlg | complete |  |
| SevenIsland_Harbor_Frlg | complete |  |
| SevenIsland_House_Room1_Frlg | complete |  |
| SevenIsland_House_Room2_Frlg | complete |  |
| SevenIsland_Mart_Frlg | complete |  |
| SevenIsland_PokemonCenter_1F_Frlg | complete |  |
| SevenIsland_PokemonCenter_2F_Frlg | no events |  |
| SevenIsland_SevaultCanyon_Entrance_Frlg | complete |  |
| SevenIsland_SevaultCanyon_Frlg | complete |  |
| SevenIsland_SevaultCanyon_House_Frlg | complete |  |
| SevenIsland_SevaultCanyon_TanobyKey_Frlg | complete |  |
| SevenIsland_TanobyRuins_DilfordChamber_Frlg | no events |  |
| SevenIsland_TanobyRuins_Frlg | complete |  |
| SevenIsland_TanobyRuins_LiptooChamber_Frlg | no events |  |
| SevenIsland_TanobyRuins_MoneanChamber_Frlg | no events |  |
| SevenIsland_TanobyRuins_RixyChamber_Frlg | no events |  |
| SevenIsland_TanobyRuins_ScufibChamber_Frlg | no events |  |
| SevenIsland_TanobyRuins_ViapoisChamber_Frlg | no events |  |
| SevenIsland_TanobyRuins_WeepthChamber_Frlg | no events |  |
| SevenIsland_TrainerTower_Frlg | complete |  |
| SilphCo_10F_Frlg | complete |  |
| SilphCo_11F_Frlg | complete |  |
| SilphCo_1F_Frlg | complete |  |
| SilphCo_2F_Frlg | complete |  |
| SilphCo_3F_Frlg | complete |  |
| SilphCo_4F_Frlg | complete |  |
| SilphCo_5F_Frlg | complete |  |
| SilphCo_6F_Frlg | complete |  |
| SilphCo_7F_Frlg | complete |  |
| SilphCo_8F_Frlg | complete |  |
| SilphCo_9F_Frlg | complete |  |
| SilphCo_Elevator_Frlg | complete |  |
| SixIsland_AlteringCave_Frlg | no events |  |
| SixIsland_DottedHole_1F_Frlg | no events |  |
| SixIsland_DottedHole_B1F_Frlg | no events |  |
| SixIsland_DottedHole_B2F_Frlg | no events |  |
| SixIsland_DottedHole_B3F_Frlg | no events |  |
| SixIsland_DottedHole_B4F_Frlg | no events |  |
| SixIsland_DottedHole_SapphireRoom_Frlg | complete |  |
| SixIsland_Frlg | complete |  |
| SixIsland_GreenPath_Frlg | complete |  |
| SixIsland_Harbor_Frlg | complete |  |
| SixIsland_House_Frlg | complete |  |
| SixIsland_Mart_Frlg | complete |  |
| SixIsland_OutcastIsland_Frlg | complete |  |
| SixIsland_PatternBush_Frlg | complete |  |
| SixIsland_PokemonCenter_1F_Frlg | complete |  |
| SixIsland_PokemonCenter_2F_Frlg | no events |  |
| SixIsland_RuinValley_Frlg | complete |  |
| SixIsland_WaterPath_Frlg | complete |  |
| SixIsland_WaterPath_House1_Frlg | complete |  |
| SixIsland_WaterPath_House2_Frlg | complete |  |
| ThreeIsland_BerryForest_Frlg | complete |  |
| ThreeIsland_BondBridge_Frlg | complete |  |
| ThreeIsland_DunsparceTunnel_Frlg | complete |  |
| ThreeIsland_Frlg | complete | bikers are SE trainers on the island; woman said 'wouldn't want them here again' -> fixed; FRLG gang scene unreachable (scene var 4) |
| ThreeIsland_Harbor_Frlg | complete |  |
| ThreeIsland_House1_Frlg | complete |  |
| ThreeIsland_House2_Frlg | complete |  |
| ThreeIsland_House3_Frlg | complete |  |
| ThreeIsland_House4_Frlg | complete |  |
| ThreeIsland_House5_Frlg | complete |  |
| ThreeIsland_Mart_Frlg | complete | 'glad bikers left' -> calmed down |
| ThreeIsland_PokemonCenter_1F_Frlg | complete |  |
| ThreeIsland_PokemonCenter_2F_Frlg | no events |  |
| ThreeIsland_Port_Frlg | complete | 'BIKERS ran off' -> calmed down |
| TradeCenter_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_1F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_2F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_3F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_4F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_5F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_6F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_7F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_8F_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_Elevator_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_Lobby_Frlg | complete | engine-driven challenge; texts read |
| TrainerTower_Roof_Frlg | complete | engine-driven challenge; texts read |
| TwoIsland_CapeBrink_Frlg | complete |  |
| TwoIsland_CapeBrink_House_Frlg | complete |  |
| TwoIsland_Frlg | complete | BUG: shop state recomputed from flags -> opened as 'new' and thanked player for LOSTELLE; state now sets the shop flags (Kanto state v7) |
| TwoIsland_Harbor_Frlg | complete |  |
| TwoIsland_House_Frlg | complete |  |
| TwoIsland_JoyfulGameCorner_Frlg | complete | Lostelle rescue scene unreachable (var 4) |
| TwoIsland_PokemonCenter_1F_Frlg | complete |  |
| TwoIsland_PokemonCenter_2F_Frlg | no events |  |
| UndergroundPath_EastEntrance_Frlg | complete |  |
| UndergroundPath_EastWestTunnel_Frlg | no events |  |
| UndergroundPath_NorthEntrance_Frlg | complete |  |
| UndergroundPath_NorthSouthTunnel_Frlg | no events |  |
| UndergroundPath_SouthEntrance_Frlg | complete |  |
| UndergroundPath_WestEntrance_Frlg | complete |  |
| UnionRoom_Frlg | complete |  |
| VermilionCity_Frlg | complete | old man said S.S. ANNE 'is in port' while ship is gone (my earlier edit was wrong) -> fixed |
| VermilionCity_Gym_Frlg | complete |  |
| VermilionCity_House1_Frlg | complete |  |
| VermilionCity_House2_Frlg | complete |  |
| VermilionCity_House3_Frlg | complete |  |
| VermilionCity_Mart_Frlg | complete |  |
| VermilionCity_PokemonCenter_1F_Frlg | complete |  |
| VermilionCity_PokemonCenter_2F_Frlg | no events |  |
| VermilionCity_PokemonFanClub_Frlg | complete |  |
| ViridianCity_Frlg | complete | coffee man asked about a TEACHY TV the player never got -> asks only if owned |
| ViridianCity_Gym_Frlg | complete |  |
| ViridianCity_House_Frlg | complete |  |
| ViridianCity_Mart_Frlg | complete |  |
| ViridianCity_PokemonCenter_1F_Frlg | complete |  |
| ViridianCity_PokemonCenter_2F_Frlg | no events |  |
| ViridianCity_School_Frlg | complete |  |
| ViridianForest_Frlg | complete |  |

### Sinnoh

| Map | Status | Notes |
|---|---|---|
| AcuityLakefront_sinnoh | complete |  |
| AmitySquare_sinnoh | complete | daily berry gift (bag-full check added earlier) |
| CanalaveCity_Gym_sinnoh | complete |  |
| CanalaveCity_HarborInn_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| CanalaveCity_House1_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| CanalaveCity_House2_sinnoh | complete | move deleter is real |
| CanalaveCity_House3_sinnoh | complete | LUNAR WING states |
| CanalaveCity_House4_sinnoh | complete |  |
| CanalaveCity_Library_F1_sinnoh | complete |  |
| CanalaveCity_Library_F2_sinnoh | complete |  |
| CanalaveCity_Library_F3_sinnoh | complete | Lake Valor explosion flags never set in SE (only base text reachable) |
| CanalaveCity_Mart_sinnoh | complete |  |
| CanalaveCity_PokemonCenter_1F_sinnoh | complete |  |
| CanalaveCity_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| CanalaveCity_sinnoh | complete | DAWN arrival scene, ELDRITCH states, ship menu |
| CelesticTown_House1_sinnoh | complete |  |
| CelesticTown_House2_sinnoh | complete |  |
| CelesticTown_House3_sinnoh | complete |  |
| CelesticTown_House4_sinnoh | complete |  |
| CelesticTown_PokemonCenter_1F_sinnoh | complete |  |
| CelesticTown_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| CelesticTown_Ruins_sinnoh | complete | SURF gift (bag check, ROM-tested earlier); Old CHARM branch |
| CelesticTown_sinnoh | complete |  |
| EternaCity_CycleShop_sinnoh | complete |  |
| EternaCity_Flat1_F1_sinnoh | complete | in-game trade; name rater is real |
| EternaCity_Flat1_F2_sinnoh | complete |  |
| EternaCity_Flat1_F3_sinnoh | complete |  |
| EternaCity_GalacticBuilding_1F_sinnoh | complete |  |
| EternaCity_GalacticBuilding_2F_sinnoh | complete |  |
| EternaCity_GalacticBuilding_3F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| EternaCity_GalacticBuilding_4F_sinnoh | complete | Travis quest step, GIBLE reward |
| EternaCity_GalacticBuilding_B1F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| EternaCity_Gym_sinnoh | complete |  |
| EternaCity_HerbShop_sinnoh | complete |  |
| EternaCity_House1_sinnoh | complete | inscription man asked about a second inscription and never told it -> text closes the thought |
| EternaCity_House2_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| EternaCity_Mart_sinnoh | complete |  |
| EternaCity_PokemonCenter_F1_sinnoh | complete |  |
| EternaCity_PokemonCenter_F2_sinnoh | complete |  |
| EternaCity_UndergroundManHouse_sinnoh | complete | daily fossil gift |
| EternaCity_sinnoh | complete | CYRUS/CYNTHIA statue scene hidden (HIDE_ETERNA_STATUE set by state init) |
| EternaForest_sinnoh | complete | honey tree, ZACIAN |
| FightArea_House1_sinnoh | complete |  |
| FightArea_House2_sinnoh | complete | Item Expert asked 'Care to know?' and stopped -> gives his recommendations |
| FightArea_Mart_sinnoh | complete |  |
| FightArea_PokemonCenter_1F_sinnoh | complete |  |
| FightArea_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| FightArea_sinnoh | complete | BARRY multi/PALMER/BUCK scene hidden by state init; SUPER ROD gift; ferry |
| FloaromaMeadow_House_sinnoh | complete |  |
| FloaromaMeadow_sinnoh | complete |  |
| FloaromaTown_FlowerShop_sinnoh | complete |  |
| FloaromaTown_House1_sinnoh | complete | girl said 'Here's the TM for PLUCK!' and gave nothing (no such TM) -> text fixed |
| FloaromaTown_House2_sinnoh | complete |  |
| FloaromaTown_Mart_sinnoh | complete |  |
| FloaromaTown_PokemonCenter_1F_sinnoh | complete |  |
| FloaromaTown_sinnoh | complete | GRACIDEA needs SHAYMIN |
| FloaromaTwon_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| FlowerParadise_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| FuegoIronworks_Inside_sinnoh | complete | STAR PIECE exchange |
| FuegoIronworks_sinnoh | complete |  |
| FullmoonIsland_Forest_sinnoh | complete |  |
| FullmoonIsland_sinnoh | complete |  |
| GalacticHQ_1F_sinnoh | complete |  |
| GalacticHQ_2F_sinnoh | complete |  |
| GalacticHQ_3F_sinnoh | complete |  |
| GalacticHQ_4F_sinnoh | complete | CYRUS final step |
| GalacticHQ_B1F_sinnoh | complete |  |
| GalacticHQ_B2F_sinnoh | complete |  |
| GalacticHQ_ControlRoom_sinnoh | complete |  |
| GalacticHQ_Hall_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| GalacticHQ_Laboratory_sinnoh | complete |  |
| GreatMarsh_sinnoh | complete |  |
| HallOfOrigin_sinnoh | complete | ARCEUS |
| HearthomeCity_EastGate_sinnoh | complete |  |
| HearthomeCity_Flat1_F1_sinnoh | complete |  |
| HearthomeCity_Flat1_F2_sinnoh | complete |  |
| HearthomeCity_Flat2_F1_sinnoh | complete |  |
| HearthomeCity_Flat2_F2_sinnoh | complete |  |
| HearthomeCity_ForeignBuilding_sinnoh | complete |  |
| HearthomeCity_Gym_sinnoh | complete | guide/statue checked BADGE3 (MAYLENE) but FANTINA gives BADGE5 -> fixed; same mix-up fixed in Pastoria (5->4) and Veilstone (4->3) gyms, Mr. Goods (Hearthome) and a Pastoria NPC |
| HearthomeCity_House1_sinnoh | complete | BEBE EEVEE gift |
| HearthomeCity_Mart_sinnoh | complete |  |
| HearthomeCity_PoffinHouse_sinnoh | complete | advice described Poffin cooking -> BERRY BLENDER advice |
| HearthomeCity_PokemonCenter_1F_sinnoh | complete | sent player to the Fan Club for the POKéBLOCK CASE (it is given at the POKéBLOCK HOUSE) -> fixed; KANTO request quest 0..3 |
| HearthomeCity_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| HearthomeCity_PokemonFanClub_sinnoh | complete |  |
| HearthomeCity_WestGate_sinnoh | complete |  |
| HearthomeCity_sinnoh | complete | LUCAS rival 2 (3 starters), WALLY Sinnoh quest, Mr. Goods (badge fixed), CONTEST guide |
| HotelGrandLake_sinnoh | complete |  |
| IcebergRuins_sinnoh | complete |  |
| IronIsland_1F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| IronIsland_B1F_Left_sinnoh | complete |  |
| IronIsland_B1F_Right_sinnoh | complete |  |
| IronIsland_B2F_Left_sinnoh | complete | Platinum RILEY B2F egg scene hidden; SE RILEY at the entrance |
| IronIsland_B2F_Right_sinnoh | complete |  |
| IronIsland_B3F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| IronIsland_House_sinnoh | complete | BYRON said 'Take this as my apology!' and gave nothing -> METAL COAT once (flag 0x32F8) |
| IronIsland_sinnoh | complete | RILEY egg (party check) |
| IronRuins_sinnoh | complete |  |
| JubilifeCity_Flat1_F1_sinnoh | complete |  |
| JubilifeCity_Flat1_F2_sinnoh | complete |  |
| JubilifeCity_Flat1_F3_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| JubilifeCity_Flat2_F1_sinnoh | complete |  |
| JubilifeCity_Flat2_F2_sinnoh | complete |  |
| JubilifeCity_Flat2_F3_sinnoh | complete |  |
| JubilifeCity_Flat3_F1_sinnoh | complete |  |
| JubilifeCity_Flat3_F2_sinnoh | complete |  |
| JubilifeCity_Flat3_F3_sinnoh | complete |  |
| JubilifeCity_JubilifeTV_F1_sinnoh | complete | lottery read; fitting-room invitation -> closed for redecorating |
| JubilifeCity_JubilifeTV_F2_sinnoh | complete | dress-up photo promise -> boudoir being redecorated |
| JubilifeCity_JubilifeTV_F3_sinnoh | complete |  |
| JubilifeCity_JubilifeTV_F4_sinnoh | complete |  |
| JubilifeCity_Mart_sinnoh | complete |  |
| JubilifeCity_PokemonCenter_1F_sinnoh | complete |  |
| JubilifeCity_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| JubilifeCity_PokemonSchool_sinnoh | complete | two students accepted a battle that never started -> they now defer to the teacher |
| JubilifeCity_PoketchCompany_F1_sinnoh | complete |  |
| JubilifeCity_PoketchCompany_F2_sinnoh | complete |  |
| JubilifeCity_PoketchCompany_F3_sinnoh | complete |  |
| JubilifeCity_sinnoh | complete | clown quiz/CATCHING CHARM; LOOKER greeting assumed a guide friend -> fixed |
| LakeAcuity_Cavern_sinnoh | complete |  |
| LakeAcuity_sinnoh | complete | JUPITER step 2 |
| LakeValor_Cavern_sinnoh | complete |  |
| LakeValor_sinnoh | complete | SATURN step 3 |
| LakeVerity_Cavern_sinnoh | complete |  |
| LakeVerity_LowWater_sinnoh | unreachable | no warp leads here (Platinum story map) |
| LakeVerity_sinnoh | complete | MARS step 1 |
| LostTower_1F_sinnoh | complete |  |
| LostTower_2F_sinnoh | complete |  |
| LostTower_3F_sinnoh | complete |  |
| LostTower_4F_sinnoh | complete |  |
| LostTower_5F_sinnoh | complete |  |
| ManiacTunnel_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_1F_North_Room1_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_1F_North_Room2_sinnoh | complete | ICEBERG RUINS entrance after Sinnoh League |
| MtCoronet_1F_South_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_1F_TunnelRoom_sinnoh | complete |  |
| MtCoronet_2F_sinnoh | complete |  |
| MtCoronet_3F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_4F_Room1_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_4F_Room3_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_5F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_6F_sinnoh | complete |  |
| MtCoronet_B1F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_Outside_North_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| MtCoronet_Outside_South_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| NewmoonIsland_Forest_sinnoh | complete |  |
| NewmoonIsland_sinnoh | complete |  |
| OldChateau_2F_sinnoh | complete | ROTOM |
| OldChateau_DiningRoom_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| OldChateau_Entrance_sinnoh | complete | ROTOM CATALOG |
| OldChateau_SideRoom_1_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| OldChateau_SideRoom_2_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| OreburghCity_Flat1_F1_sinnoh | complete |  |
| OreburghCity_Flat1_F2_sinnoh | complete |  |
| OreburghCity_Flat2_F1_sinnoh | complete | girl accepted a MACHOP-for-ABRA trade that never happened -> she backs out |
| OreburghCity_Flat2_F2_sinnoh | complete |  |
| OreburghCity_Flat3_F1_sinnoh | complete |  |
| OreburghCity_Flat3_F2_sinnoh | complete |  |
| OreburghCity_Gym_sinnoh | complete |  |
| OreburghCity_House1_sinnoh | complete |  |
| OreburghCity_House2_sinnoh | complete |  |
| OreburghCity_House3_sinnoh | complete |  |
| OreburghCity_Mart_sinnoh | complete |  |
| OreburghCity_MiningMuseum_2F_sinnoh | complete |  |
| OreburghCity_MiningMuseum_sinnoh | complete | fossil revival |
| OreburghCity_PokemonCenter_1F_sinnoh | complete | kid assumed the player has a Vs. Recorder -> fixed |
| OreburghCity_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| OreburghCity_sinnoh | complete | STEVEN Sinnoh quest |
| OreburghGate_1F_sinnoh | complete | hiker praised the COAL BADGE before it was won -> branch on BADGE1 |
| OreburghGate_B1F_sinnoh | complete |  |
| OreburghMine_B1F_sinnoh | complete |  |
| OreburghMine_B2F_sinnoh | complete |  |
| PastoriaCity_GreatMarshGate_sinnoh | complete | Galar trio (room check), safari fee, five-catch prize |
| PastoriaCity_Gym_sinnoh | complete | guide/statue badge fixed (5->4) |
| PastoriaCity_House1_sinnoh | complete |  |
| PastoriaCity_House2_sinnoh | complete | scarf man shares the SLATEPORT fan club logic |
| PastoriaCity_House3_sinnoh | complete |  |
| PastoriaCity_House4_sinnoh | complete | move relearner is real |
| PastoriaCity_House5_sinnoh | complete |  |
| PastoriaCity_Mart_sinnoh | complete |  |
| PastoriaCity_PokemonCenter_1F_sinnoh | complete |  |
| PastoriaCity_PokemonCenter_2F_sinnoh | complete |  |
| PastoriaCity_sinnoh | complete | GALACTIC bomb scene hidden by state init; NPC badge check fixed (5->4) |
| PokemonLeague_AaronRoom_sinnoh | complete | rematch repeated the first-meeting intro -> own rematch greeting |
| PokemonLeague_BerthaRoom_sinnoh | complete | rematch repeated the first-meeting intro -> own rematch greeting |
| PokemonLeague_ChampionRoom_sinnoh | complete | CYNTHIA first/rematch (fixed earlier) |
| PokemonLeague_FlintRoom_sinnoh | complete | intro is only '…', fine for rematch |
| PokemonLeague_HallOfFameRoom_sinnoh | complete |  |
| PokemonLeague_LucianRoom_sinnoh | complete | rematch repeated 'allow me to introduce myself' -> own rematch greeting |
| PokemonLeague_NorthPokemonCenter_1F_sinnoh | complete | daily league lock |
| PokemonLeague_NorthPokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| PokemonLeague_SouthPokemonCenter_1F_sinnoh | complete |  |
| PokemonLeague_SouthPokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| PokemonMansion_MaidsRoom_sinnoh | complete |  |
| PokemonMansion_Office_sinnoh | complete | Backlot daily trophy garden; 'Would you like to read it?' book had no answer -> text |
| PokemonMansion_sinnoh | complete | maid knockout challenge |
| PokmonLeague_sinnoh | complete |  |
| RavagedPath_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| ResortArea_House_sinnoh | complete | boy claimed the player had seen every SINNOH POKéMON unconditionally -> question |
| ResortArea_PokemonCenter_1F_sinnoh | complete |  |
| ResortArea_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| ResortArea_RibbonSyndicate_F1_sinnoh | complete |  |
| ResortArea_RibbonSyndicate_F2_sinnoh | complete | daily spa |
| ResortArea_Villa_sinnoh | complete |  |
| ResortArea_sinnoh | complete | villa gift |
| RockPeakRuins_sinnoh | complete |  |
| Route201_sinnoh | complete |  |
| Route202_sinnoh | complete |  |
| Route203_sinnoh | complete |  |
| Route204_sinnoh | complete |  |
| Route205_House_sinnoh | complete | 'Rest a while' said the team was refreshed without healing -> real party heal |
| Route205_North_sinnoh | complete |  |
| Route205_South_sinnoh | complete |  |
| Route206_North_sinnoh | complete | EXP. SHARE gift (35 seen) |
| Route206_South_sinnoh | complete |  |
| Route206_sinnoh | complete |  |
| Route207_sinnoh | complete |  |
| Route208_Access_sinnoh | complete |  |
| Route208_House_sinnoh | complete | berry master daily; mulch shop is a real mart |
| Route208_sinnoh | complete | ODD KEYSTONE man told the player to talk to people underground (closed) -> points to the Route 209 pillar where SPIRITOMB is |
| Route209_Access_sinnoh | complete |  |
| Route209_sinnoh | complete | GOOD ROD gift; SPIRITOMB pillar |
| Route210_Cafe_sinnoh | complete | waitress offered MOOMOO MILK with no sale -> real yes/no purchase (500) |
| Route210_House_sinnoh | complete | DRACO METEOR tutor. Reached through the owner's new stairs at (84,7)–(85,7) from (84,9) in ROM, both ways (enter and leave). Tutor tested in ROM with a Dragonite at 255 friendship: YES/NO, then the DRACO METEOR menu, then the party screen. Greeting "Ah, it is you…" (they had never met) replaced with "Ah, a TRAINER made it all the way up here!" | |
| Route210_North_sinnoh | complete |  |
| Route210_South_sinnoh | complete | Platinum CYNTHIA Old CHARM scene hidden by state init |
| Route211_East_sinnoh | complete |  |
| Route211_West_sinnoh | complete |  |
| Route212_Access_sinnoh | complete |  |
| Route212_House_sinnoh | complete | shard tutor (each option checks shards); girl pointed to the closed UNDERGROUND -> text |
| Route212_North_sinnoh | complete |  |
| Route212_South_sinnoh | complete |  |
| Route213_Access_sinnoh | complete |  |
| Route213_FootstepHouse_sinnoh | complete | Dr. Footstep offered a reading and never gave it -> real friendship reading (shared with the Verdanturf rater) |
| Route213_House1_sinnoh | complete |  |
| Route213_House2_sinnoh | complete | Reached through the owner's new stairs at (77,1)–(77,2). ROM: from the pocket (77,3) up to (77,0) and back down. ROM: from (74,5), enter, see both NPCs, leave to Route 213. Pass 5: saving on the stairs (77,1), closing mGBA and CONTINUING works (save position 77,1); the player moves up into VALOR LAKEFRONT and back down. The earlier stuck test came from the harness placing the player at elevation 0; no warp, connection or heal point puts the player on that tile. | |
| Route213_House3_sinnoh | complete |  |
| Route213_sinnoh | complete |  |
| Route214_Access_sinnoh | complete |  |
| Route214_sinnoh | complete |  |
| Route215_Access_sinnoh | complete |  |
| Route215_sinnoh | complete |  |
| Route216_House_sinnoh | complete | bed heals |
| Route216_sinnoh | complete |  |
| Route217_House1_sinnoh | complete | woman said 'The SPELL TAG… may it serve you well' and gave nothing -> SPELL TAG once (flag 0x32F9) |
| Route217_House2_sinnoh | complete |  |
| Route217_sinnoh | complete |  |
| Route218_East_sinnoh | complete | OLD ROD gift |
| Route218_West_sinnoh | complete |  |
| Route218_sinnoh | complete |  |
| Route219_sinnoh | complete |  |
| Route220_sinnoh | complete |  |
| Route221_House_sinnoh | complete | 'I'll thank you with this item' gave nothing -> EXPERT BELT once (flag 0x32FA) |
| Route221_sinnoh | complete |  |
| Route222_Access_sinnoh | complete |  |
| Route222_House1_sinnoh | complete |  |
| Route222_House2_sinnoh | complete |  |
| Route222_sinnoh | complete |  |
| Route223_sinnoh | complete |  |
| Route224_sinnoh | complete | SHAYMIN, ENAMORUS |
| Route225_Access_sinnoh | complete |  |
| Route225_House_sinnoh | complete |  |
| Route225_sinnoh | complete |  |
| Route226_Access_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| Route226_House_sinnoh | complete |  |
| Route226_sinnoh | complete |  |
| Route227_House_sinnoh | complete | 'Rest up here!' with no rest -> real party heal |
| Route227_sinnoh | complete |  |
| Route228_House1_sinnoh | complete | ultimate-move tutor (friendship 6) |
| Route228_House2_sinnoh | complete | old man saw a SUNYSHORE badge the player may not have -> neutral opening |
| Route228_sinnoh | complete | ROCK PEAK RUINS entrance after league |
| Route229_sinnoh | complete |  |
| Route230_sinnoh | complete |  |
| SandgemTown_House1_sinnoh | complete |  |
| SandgemTown_Mart_sinnoh | complete |  |
| SandgemTown_PokemonCenter_1F_sinnoh | complete |  |
| SandgemTown_PokemonCenter_2F_sinnoh | complete |  |
| SandgemTown_RivalHouse_F1_sinnoh | complete |  |
| SandgemTown_RivalHouse_F2_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SandgemTown_RowansLab_sinnoh | complete | starter choice (party/PC check) |
| SandgemTown_sinnoh | complete | LUCAS rival 1; Platinum DAWN/BARRY scene hidden |
| SeabreakPath_North_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SeabreakPath_South_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SendoffSpring_sinnoh | complete |  |
| SinnohVictoryRoad_1F_Room1_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SinnohVictoryRoad_1F_Room2_sinnoh | complete |  |
| SinnohVictoryRoad_1F_Room3_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SinnohVictoryRoad_1F_sinnoh | complete | LUCAS rival 3 |
| SinnohVictoryRoad_2F_sinnoh | complete |  |
| SinnohVictoryRoad_B1F_sinnoh | complete |  |
| SnowpointCity_Gym_1F_sinnoh | complete | ice floor |
| SnowpointCity_Gym_B1F_sinnoh | complete |  |
| SnowpointCity_House1_sinnoh | complete | in-game trade |
| SnowpointCity_House2_sinnoh | complete | shard tutor |
| SnowpointCity_Mart_sinnoh | complete |  |
| SnowpointCity_PokemonCenter_1F_sinnoh | complete | MAYLENE greeted the player by name before ever meeting -> fixed |
| SnowpointCity_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SnowpointCity_sinnoh | complete | temple guard told the player to leave while the door is walkable -> lets the CHAMPION pass |
| SnowpointTemple_1F_sinnoh | complete |  |
| SnowpointTemple_B1F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SnowpointTemple_B2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SnowpointTemple_B3F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SnowpointTemple_B4F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SnowpointTemple_B5F_sinnoh | complete | REGIGIGAS |
| SolaceonRuins_ManiacTunnelRoom_sinnoh | complete |  |
| SolaceonRuins_Room1_Northwest_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room1_Southeast_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room1_sinnoh | complete |  |
| SolaceonRuins_Room2_Northeast_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room2_Southeast_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room2_sinnoh | complete |  |
| SolaceonRuins_Room3_Northwest_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room3_Southwest_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room3_sinnoh | complete |  |
| SolaceonRuins_Room4_Southeast_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room4_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room5_Southeast_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room5_Southwest_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room5_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room6_Northwest_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room6_Southeast_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room6_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonRuins_Room7_sinnoh | complete |  |
| SolaceonTown_DayCare_sinnoh | complete | day-care lady (Hoenn script) |
| SolaceonTown_House1_sinnoh | complete | boy/mom sent the player for a Seal Case and a PC menu that do not exist -> flavor text |
| SolaceonTown_House2_sinnoh | complete |  |
| SolaceonTown_House3_sinnoh | complete |  |
| SolaceonTown_Mart_sinnoh | complete |  |
| SolaceonTown_NewsPress_sinnoh | complete | daily photo request (bag check added earlier) |
| SolaceonTown_PokemonCenter_1F_sinnoh | complete |  |
| SolaceonTown_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SolaceonTown_sinnoh | complete | day-care man |
| SpearPillar_sinnoh | complete | DIALGA/PALKIA, altar to HALL OF ORIGIN after league |
| SpringPath_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| StarkMountain_Room1_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| StarkMountain_Room2_East_sinnoh | complete |  |
| StarkMountain_Room2_West_sinnoh | complete |  |
| StarkMountain_Room3_sinnoh | complete | HEATRAN |
| StarkMountain_sinnoh | complete |  |
| SunyshoreCity_Gym_sinnoh | complete | guide counted 'seven badges' unconditionally -> generic |
| SunyshoreCity_House1_sinnoh | complete |  |
| SunyshoreCity_House2_sinnoh | complete |  |
| SunyshoreCity_House3_sinnoh | complete | UNDERGROUND chatter kept as flavor (UNDERGROUND MAN says it is closed to visitors) |
| SunyshoreCity_House4_sinnoh | complete |  |
| SunyshoreCity_Market_sinnoh | complete | Seal Case errand and 'Effort Ribbon' remark -> fixed |
| SunyshoreCity_Mart_sinnoh | complete |  |
| SunyshoreCity_PokemonCenter_1F_sinnoh | complete | kid assumed seven badges -> generic |
| SunyshoreCity_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SunyshoreCity_VistaLighthouse_sinnoh | complete |  |
| SunyshoreCity_sinnoh | complete |  |
| SurvivalArea_Battleground_sinnoh | complete | welcome said the player was BUCK's friend before meeting him -> GYM LEADERS vouch; CHERYL/MIRA first greetings no longer assume they know the player; daily leader rematches read |
| SurvivalArea_House1_sinnoh | complete | shard tutor |
| SurvivalArea_House2_sinnoh | complete |  |
| SurvivalArea_Mart_sinnoh | complete |  |
| SurvivalArea_PokemonCenter_1F_sinnoh | complete |  |
| SurvivalArea_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| SurvivalArea_sinnoh | complete | BARRY's first battle spoke as an old friend -> introduces himself |
| TrophyGarden_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| TurnbackCave_Entrance_sinnoh | complete |  |
| TurnbackCave_GiratinaRoom_sinnoh | complete | portal asked 'leap in?' as a sign with no answer -> portal is closed |
| TurnbackCave_Pillar1_sinnoh | complete |  |
| TurnbackCave_Pillar2_sinnoh | complete |  |
| TurnbackCave_Pillar3_sinnoh | complete |  |
| TurnbackCave_Room1_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| TurnbackCave_Room2_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| TurnbackCave_Room3_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| TwinleafTown_Haouse1_sinnoh | complete |  |
| TwinleafTown_House2_sinnoh | complete |  |
| TwinleafTown_MainHouse_1F_sinnoh | complete |  |
| TwinleafTown_MainHouse_2F_sinnoh | complete | Platinum BARRY scene hidden |
| TwinleafTown_sinnoh | complete |  |
| Twinleaf_Town_RivalsHouse_F1_sinnoh | complete |  |
| Twinleaf_Town_RivalsHouse_F2_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| ValleyWindoworks_Indoor_sinnoh | complete |  |
| ValleyWindworks_sinnoh | complete | LOOKER scene hidden; DRIFLOON |
| ValorLakefront_House1_sinnoh | complete |  |
| ValorLakefront_House2_sinnoh | complete |  |
| ValorLakefront_Restaurant_sinnoh | complete | double battles per table |
| ValorLakefront_sinnoh | complete | Platinum CYNTHIA SecretPotion scene hidden; SUITE KEY lady |
| VeilstoneCity_DepartmentStore_1F_sinnoh | complete |  |
| VeilstoneCity_DepartmentStore_2F_sinnoh | complete | receptionist greeted the player by name -> generic |
| VeilstoneCity_DepartmentStore_3F_sinnoh | complete | same |
| VeilstoneCity_DepartmentStore_4F_sinnoh | complete | same |
| VeilstoneCity_DepartmentStore_5F_sinnoh | complete | vending machine asked for a drink and did nothing -> real vending machine |
| VeilstoneCity_DepartmentStore_Roof_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| VeilstoneCity_GalacticWarehouse_sinnoh | complete | CHARON step 4 |
| VeilstoneCity_GameCorner_sinnoh | complete | two NPCs sent the player 'next door' for a COIN CASE nobody gives -> fixed |
| VeilstoneCity_Gym_sinnoh | complete | badge check fixed (4->3) |
| VeilstoneCity_House1_sinnoh | complete |  |
| VeilstoneCity_House2_sinnoh | complete | PORYGON gift |
| VeilstoneCity_House3_sinnoh | complete | massage girl promised a lesson 'tomorrow' forever -> no promise |
| VeilstoneCity_House4_sinnoh | complete | clown COIN CASE game |
| VeilstoneCity_PokemonCenter_1F_sinnoh | complete |  |
| VeilstoneCity_PokemonCenter_2F_sinnoh | no events | no visible events (objects, if any, hidden by state flags) |
| VeilstoneCity_PrizeExchange_sinnoh | complete | Hidden Power reader offered a reading he never gives -> text |
| VeilstoneCity_sinnoh | complete | LOOKER quest 0..8 read; LOOKER called the player SINNOH CHAMPION before the league -> HOENN; Platinum warehouse scenes hidden |
| VerityLakefront_sinnoh | complete |  |
| WaywardCave_1F_sinnoh | complete |  |
| WaywardCave_B1F_sinnoh | complete | ETERNATUS |

### Hoenn

Hoenn plays the Emerald story; Super Emerald changed 192 of its maps. Status: **complete** = the Super Emerald changes were reviewed, and (pass 5) every unchanged Emerald map was read text by text with its events and appearance conditions; **unreachable** = unused map.

| Map | Status | Notes |
|---|---|---|
| AbandonedShip_CaptainsOffice | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Corridors_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Corridors_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Deck | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_HiddenFloorCorridors | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| AbandonedShip_HiddenFloorRooms | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Room_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Rooms2_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Rooms2_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Rooms_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Rooms_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Underwater1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AbandonedShip_Underwater2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AlteringCave | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| AncientTomb | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| AquaHideout_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| AquaHideout_B1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| AquaHideout_B2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| ArtisanCave_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| ArtisanCave_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleColosseum_2P | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleColosseum_4P | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattleArenaBattleRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattleArenaCorridor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattleArenaLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleDomeBattleRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleDomeCorridor | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleDomeLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleDomePreBattleRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleFactoryBattleRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattleFactoryLobby | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattleFactoryPreBattleRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePalaceBattleRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePalaceCorridor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePalaceLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattlePikeCorridor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePikeLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattlePikeRoomFinal | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePikeRoomNormal | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePikeRoomWildMons | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePikeThreePathRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePyramidFloor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattlePyramidLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattlePyramidTop | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_BattleTowerBattleRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleTowerCorridor | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleTowerElevator | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleTowerLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleTowerMultiBattleRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleTowerMultiCorridor | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_BattleTowerMultiPartnerRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_ExchangeServiceCorner | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Lounge1 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_Lounge2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Lounge3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Lounge4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Lounge5 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_Lounge6 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Lounge7 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Lounge8 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Lounge9 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_OutsideEast | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_OutsideWest | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleFrontier_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_RankingHall | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_ReceptionGate | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleFrontier_ScottsHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePark | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattlePark_Access | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattlePyramidSquare01 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare02 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare03 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare04 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare05 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare06 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare07 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare08 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare09 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare10 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare11 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare12 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare13 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare14 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare15 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattlePyramidSquare16 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| BattleTowe_Elevator_Sinnoh | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleTower_BattleRoom_Sinnoh | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleTower_Corridor_Sinnoh | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BattleTower_Sinnoh | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BirthIsland_Exterior | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| BirthIsland_Harbor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| CaveOfOrigin_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| CaveOfOrigin_B1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| CaveOfOrigin_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| CaveOfOrigin_UnusedRubySapphireMap1 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| CaveOfOrigin_UnusedRubySapphireMap2 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| CaveOfOrigin_UnusedRubySapphireMap3 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| ContestHall | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| ContestHallBeauty | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| ContestHallCool | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| ContestHallCute | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| ContestHallSmart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| ContestHallTough | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| DesertRuins | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| DesertUnderpass | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| DewfordTown | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| DewfordTown_Gym | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| DewfordTown_Hall | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| DewfordTown_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| DewfordTown_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| DewfordTown_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| DewfordTown_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| EverGrandeCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_ChampionsRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_DrakesRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_GlaciasRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_Hall1 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_Hall2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| EverGrandeCity_Hall3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| EverGrandeCity_Hall4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| EverGrandeCity_Hall5 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| EverGrandeCity_HallOfFame | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_PhoebesRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_PokemonCenter_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_PokemonCenter_2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_PokemonLeague_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| EverGrandeCity_PokemonLeague_2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| EverGrandeCity_SidneysRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FallarborTown | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FallarborTown_BattleTentBattleRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FallarborTown_BattleTentCorridor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FallarborTown_BattleTentLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FallarborTown_CozmosHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FallarborTown_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FallarborTown_MoveRelearnersHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FallarborTown_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FallarborTown_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FarawayIsland_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FarawayIsland_Interior | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FieryPath | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FortreeCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FortreeCity_DecorationShop | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_Gym | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| FortreeCity_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_House3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_House4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_House5 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| FortreeCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| GraniteCave_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| GraniteCave_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| GraniteCave_B2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| GraniteCave_StevensRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| HearthomeCity_ContestHall | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| HearthomeCity_ContestLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| InsideOfTruck | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| IslandCave | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| JaggedPass | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LavaridgeTown | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LavaridgeTown_Gym_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LavaridgeTown_Gym_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LavaridgeTown_HerbShop | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LavaridgeTown_House | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LavaridgeTown_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LavaridgeTown_PokemonCenter_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LavaridgeTown_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_ContestHall | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_ContestLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_CoveLilyMotel_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_CoveLilyMotel_2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_DepartmentStoreElevator | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_DepartmentStoreRooftop | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_DepartmentStore_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_DepartmentStore_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_DepartmentStore_3F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_DepartmentStore_4F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_DepartmentStore_5F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_Harbor | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_House3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_House4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_LilycoveMuseum_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_LilycoveMuseum_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_MoveDeletersHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LilycoveCity_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LilycoveCity_PokemonTrainerFanClub | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LittlerootTown | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LittlerootTown_BrendansHouse_1F | complete | Only change from Emerald: NORMAN's line asking the player to come to PETALBURG GYM (pass 3). Every text read with its event and condition (pass 5) |
| LittlerootTown_BrendansHouse_2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| LittlerootTown_MaysHouse_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LittlerootTown_MaysHouse_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| LittlerootTown_ProfessorBirchsLab | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MagmaHideout_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MagmaHideout_2F_1R | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MagmaHideout_2F_2R | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MagmaHideout_2F_3R | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MagmaHideout_3F_1R | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MagmaHideout_3F_2R | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MagmaHideout_3F_3R | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MagmaHideout_4F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MarineCave_End | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MarineCave_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MauvilleCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MauvilleCity_BikeShop | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MauvilleCity_GameCorner | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MauvilleCity_Gym | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MauvilleCity_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MauvilleCity_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MauvilleCity_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MauvilleCity_PokemonCenter_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MauvilleCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MeteorFalls_1F_1R | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MeteorFalls_1F_2R | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MeteorFalls_B1F_1R | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MeteorFalls_B1F_2R | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MeteorFalls_StevensCave | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MirageTower_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MirageTower_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MirageTower_3F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MirageTower_4F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MossdeepCity_GameCorner_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_GameCorner_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_Gym | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MossdeepCity_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_House3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_House4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_PokemonCenter_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MossdeepCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_SpaceCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MossdeepCity_SpaceCenter_2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MossdeepCity_StevensHouse | complete | Pass 5: STEVEN said in SINNOH he was going home to MOSSDEEP ("Come visit"). With VAR_SE_STEVEN_QUEST 3 he is home with a new line, and his old "I won't return for some time" letter and note are gone. ROM: STEVEN present and talking, table empty |
| MtChimney | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtChimney_CableCarStation | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| MtPyre_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtPyre_2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtPyre_3F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtPyre_4F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtPyre_5F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtPyre_6F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtPyre_Exterior | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| MtPyre_Summit | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| NavelRock_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Bottom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| NavelRock_Down01 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down02 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down03 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down04 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down05 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down06 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down07 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down08 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down09 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down10 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Down11 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Exterior | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Fork | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Harbor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Top | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| NavelRock_Up1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Up2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Up3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NavelRock_Up4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NewMauville_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| NewMauville_Inside | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| OldaleTown | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| OldaleTown_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| OldaleTown_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| OldaleTown_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| OldaleTown_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| OldaleTown_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PacifidlogTown | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PacifidlogTown_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PacifidlogTown_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PacifidlogTown_House3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PacifidlogTown_House4 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PacifidlogTown_House5 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PacifidlogTown_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PacifidlogTown_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PetalburgCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PetalburgCity_Gym | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PetalburgCity_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PetalburgCity_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PetalburgCity_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PetalburgCity_PokemonCenter_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PetalburgCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| PetalburgCity_WallysHouse | complete | Pass 5: WALLY's parents now follow his journey (VAR_SE_WALLY_QUEST): letters from abroad (1–2) and his return to VERDANTURF (3). The Emerald line "he can't go far by himself" no longer contradicts meeting him in JOHTO. ROM: father's letter line at stage 1 |
| PetalburgWoods | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PokemonWorldTournamentCorridor | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PokemonWorldTournamentLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PokemonWorldTournamentPreBattleRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PokemonWorldTournamentRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| PokemonWorldTournament_Johto | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| RecordCorner | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route101 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route102 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route103 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route104 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route104_MrBrineysHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route104_PrettyPetalFlowerShop | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route105 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route106 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route107 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route108 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route109 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route109_SeashoreHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route110_SeasideCyclingRoadNorthEntrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_SeasideCyclingRoadSouthEntrance | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route110_TrickHouseCorridor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHouseEnd | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route110_TrickHouseEntrance | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route110_TrickHousePuzzle1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHousePuzzle2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHousePuzzle3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHousePuzzle4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHousePuzzle5 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHousePuzzle6 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHousePuzzle7 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route110_TrickHousePuzzle8 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route111 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route111_OldLadysRestStop | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route111_WinstrateFamilysHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route112 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route112_CableCarStation | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route113 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route113_GlassWorkshop | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route114 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route114_FossilManiacsHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route114_FossilManiacsTunnel | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route114_LanettesHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route115 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route116 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route116_TunnelersRestHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route117 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route117_PokemonDayCare | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route118 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route119 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route119_House | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route119_WeatherInstitute_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route119_WeatherInstitute_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route120 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route121 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route121_SafariZoneEntrance | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route122 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route123 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route123_BerryMastersHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route124 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route124_DivingTreasureHuntersHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Route125 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route126 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route127 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route128 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route129 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route130 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route131 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route132 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route133 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| Route134 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| RustboroCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| RustboroCity_CuttersHouse | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_DevonCorp_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_DevonCorp_2F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| RustboroCity_DevonCorp_3F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| RustboroCity_Flat1_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_Flat1_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_Flat2_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| RustboroCity_Flat2_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_Flat2_3F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_Gym | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_House3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RustboroCity_PokemonSchool | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| RusturfTunnel | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SSTidalCorridor | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SSTidalLowerDeck | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SSTidalRooms | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SafariZone_North | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SafariZone_Northeast | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SafariZone_Northwest | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SafariZone_RestHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SafariZone_South | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SafariZone_Southeast | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SafariZone_Southwest | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| ScorchedSlab | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room5 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room6 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room7 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room8 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SeafloorCavern_Room9 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SealedChamber_InnerRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SealedChamber_OuterRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BlueCave1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BlueCave2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BlueCave3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BlueCave4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BrownCave1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BrownCave2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BrownCave3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_BrownCave4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_RedCave1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_RedCave2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_RedCave3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_RedCave4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Shrub1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Shrub2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Shrub3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Shrub4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Tree1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Tree2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Tree3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_Tree4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_YellowCave1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_YellowCave2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_YellowCave3 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SecretBase_YellowCave4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| ShoalCave_HighTideEntranceRoom | unreachable | loaded only as a layout swap via `setmaplayoutindex` from the low-tide room (code) |
| ShoalCave_HighTideInnerRoom | unreachable | loaded only as a layout swap via `setmaplayoutindex` from the low-tide room (code) |
| ShoalCave_LowTideEntranceRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| ShoalCave_LowTideIceRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| ShoalCave_LowTideInnerRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| ShoalCave_LowTideLowerRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| ShoalCave_LowTideStairsRoom | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SkyPillar_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SkyPillar_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SkyPillar_3F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SkyPillar_4F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SkyPillar_5F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SkyPillar_Entrance | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SkyPillar_Outside | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SkyPillar_Top | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SlateportCity_BattleTentBattleRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_BattleTentCorridor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_BattleTentLobby | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_Harbor | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SlateportCity_House | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_NameRatersHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SlateportCity_OceanicMuseum_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_OceanicMuseum_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_PokemonCenter_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_PokemonFanClub | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_SternsShipyard_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SlateportCity_SternsShipyard_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_Gym_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_Gym_B1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_House1 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity_House2 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity_House3 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_House4 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity_House5 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity_House6 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity_House7 | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_LotadAndSeedotHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity_MysteryEventsHouse_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_MysteryEventsHouse_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SootopolisCity_PokemonCenter_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SootopolisCity_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SouthernIsland_Exterior | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| SouthernIsland_Interior | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| SunyshoreCity_LightHouse_Elevator | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| TerraCave_End | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| TerraCave_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TradeCenter | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TrainerHill_1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TrainerHill_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TrainerHill_3F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TrainerHill_4F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TrainerHill_Elevator | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TrainerHill_Entrance | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| TrainerHill_Roof | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_MarineCave | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route105 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route124 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route125 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route126 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route127 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route128 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route129 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_Route134 | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_SeafloorCavern | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_SealedChamber | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| Underwater_SootopolisCity | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| UnionRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| UnusedContestHall1 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| UnusedContestHall2 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| UnusedContestHall3 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| UnusedContestHall4 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| UnusedContestHall5 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| UnusedContestHall6 | unreachable | unused Emerald map; no warp, connection or script leads here (code) |
| VeilstoneCity_Departament_Store_Elevator | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| VerdanturfTown | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| VerdanturfTown_BattleTentBattleRoom | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| VerdanturfTown_BattleTentCorridor | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| VerdanturfTown_BattleTentLobby | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| VerdanturfTown_FriendshipRatersHouse | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| VerdanturfTown_House | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| VerdanturfTown_Mart | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| VerdanturfTown_PokemonCenter_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| VerdanturfTown_PokemonCenter_2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| VerdanturfTown_WandasHouse | complete | Pass 5: WALLY said in SINNOH he was going home to VERDANTURF, but never appeared. With VAR_SE_WALLY_QUEST 3 he is back (OnTransition clears his hide flag) with a home line; uncle and aunt get letter/home lines. ROM: WALLY present and talking at stage 3 |
| VictoryRoad_1F | complete | Super Emerald changes reviewed (objects, scripts, texts naming other regions) |
| VictoryRoad_B1F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |
| VictoryRoad_B2F | complete | Emerald map, unchanged in Super Emerald. Every text read with its event and appearance condition (pass 5); no contradiction with the four-region story, no missing hint, services work |

## Pass 7: player reports and the audit tools (start: 6a3e17fa59, 7 Dec 2026)

### Baseline

- Start: `master` at 6a3e17fa59. `make` and `make check-se` passed (0 problems).
- Public patch: v12 (BPS destination CRC C710B41A). The v16 and v17 patches
  were built for review and are not public.
- Open reports at the start: Raja (Discord: field moves menu, Galactic HQ
  floors, Fight Area pier, Pokénav hint, Eterna house, mart margins), f9nut
  (suggestions), Fossilmaniac06 (forum: My Boy freezes at the Oldale Potion and
  after the Route 103 May battle, stray tiles in the dark margins), the
  exclamation icon colour.

### Static results

| Tool | Result | Action |
|---|---|---|
| `audit_void.py` | 18 Hoenn Pokémon Center 2F maps (shared layout) had a walkable black cell at (13,5); New Bark lab's second room (HnS) had no walls, 312 walkable black cells | S2. Black cells now block in both layouts; the check runs in `make check-se` and reports 0 |
| `audit_cover.py` | 436 candidate cells; reviewed the 75 in Sinnoh by picture and map context | S4 (hides the player). Fixed 7 metatiles: Fight Area pier (Valor 0x2AD, 0x2B5), Galactic HQ floor (Facility 0x29D), Mt. Coronet snow path (Snowpoint 0x213, 0x265), Sendoff Spring / Route 225 log steps (Valor 0x25E, 0x25F). The rest are roofs, trees and bridges walked under |
| `audit_scripts.py` | 5,024 entry scripts walked. Super Emerald content: 85 scripts end without `release`; 9 flags tested but never set; no switch gaps, no gifts lost to a full Bag | See below |

Confirmed from `audit_scripts.py`:

- **Lost Tower 5F (Sinnoh), S2.** The Spell Tag and Cleanse Tag waited for
  `FLAG_SN_USED_DEFOG_IN_ROUTE_209_LOST_TOWER_5F`, which nothing sets (the map
  has no fog). Both gifts were unobtainable. The condition is removed.
- **Scripts ending without `release`, S3.** Tested in mGBA with the Cherrygrove
  Pokémon Center Chansey (prepared): the player keeps control; only NPCs stay
  frozen until the map reloads. Not a soft lock, so the 85 cases stay listed
  for a later cosmetic pass.
- **Flags never set, S3/S4.** Canalave and its Library talk about the Lake
  Valor explosion, the Galactic Key and the Old Charm only in branches that
  can no longer happen; the default lines are shown. Celio's Ruby and Sapphire
  branches are skipped by design (the Sevii story is over).

Other source findings:

- **Sinnoh wild tables, open question.** 124 Sinnoh maps have a second
  `*_PostGame_Sinnoh` table (level 67, extra species such as Deerling,
  Grafaiai and Sneasler). The game reads only the first table for each map,
  so these are never used. Switching to them after the Sinnoh League would add
  species but raise wild levels, against the "keep Sinnoh's levels" decision.
  Left for the owner to decide.
- `GetStarterPokemon` accepted index 3 (one past the table). Now `>=`.
- The 13 `switch VAR_STARTER_MON` blocks (Route 103, Rustboro, Route 104, 110,
  119, Lilycove, Mauville Game Corner) had no fallback: an out-of-range value
  ended the script with the player locked. Each now falls back to the first
  starter. Route 103's rival exit also falls back when `VAR_FACING` is unexpected.

### Reports

| Report | Cause | Fix | Check |
|---|---|---|---|
| Field moves taught to a Pokémon appear outside FIELD MOVES (Raja) | Learned field moves were listed in the top menu, usable HMs in the submenu | All field moves, learned first, then usable HMs, are in FIELD MOVES (up to 8, plus Cancel) | prepared, `new_valor.sav`: Torchic shows SUMMARY / FIELD MOVES / SWITCH / ITEM / CANCEL; submenu Surf, Waterfall, Strength; B returns |
| Player hidden on the Fight Area pier (Raja video) | Planks on the top metatile layer | Layers moved down (see above) | prepared: player visible on the pier at (14,18) |
| Galactic HQ "floors like this" (Raja video) | Two causes: floor 0x29D on the top layer (fixed); black stepped edges of the floors (map design) | Layer fix; the floor shapes are left to the map author | prepared: Hall (26,6) visible |
| Pokénav Johto hint "Check in with the officer" after the Rocket case | Final hint pointed to an officer with nothing new to say | Hint now: "Team Rocket is gone for good. Sail to Kanto or Sinnoh to explore more." | source |
| Exclamation icon dark red with a pink "!" | The icon borrowed May's palette, which now holds the FireRed-style May colours | Own palette with Emerald's white and black (`OBJ_EVENT_PAL_TAG_TRAINER_ICONS`) | prepared, Route 102 Bug Catcher Rick: white box, black "!" |
| My Boy freezes at the Oldale Potion and after May (Fossilmaniac06) | Not reproduced in mGBA | Starter fallbacks above | prepared, `f9.sav`: Oldale Potion from the south; Route 103 May with starter 1 (lost: white-out to the Pokémon Center, control kept) and with an invalid starter 5 using `new_valor.sav` (battle, exit, control kept). **Report stays open**: needs the player's .sav, patch version and My Boy settings |
| Stray tiles in the dark margins (Fossilmaniac06, My Boy) | Not seen in mGBA on the same rooms | none | open; ask for a screenshot in mGBA or Pizza Boy |
| Eterna house and mart margins (Raja screenshots) | No defect found in the pictures; probably a house without an interior | none | open; ask Raja what is wrong |

Regressions rechecked: Vermilion ferry with an old save before the Rainbow
Pass (`old_verm.sav`, prepared): the dock explains the pass and the S.S. Aqua
menu offers Slateport and Olivine; boarding for Olivine works. Double-battle
experience keeps its automated test (`test/battle/exp.c`).

### f9nut's suggestions

- **L button quick menu** (after the first Pokémon; not with the L=A option):
  PC BOXES (refused in the Battle Frontier, Trainer Hill, Battle Tent, Safari
  Zone and link rooms), AUTO RUN on/off (needs the Running Shoes; with it on,
  holding B walks), INF. REPEL on/off (weaker wild Pokémon than the lead never
  appear), FLY (when a party member can use Fly, learned or through the HM,
  and Fly is allowed here; B on the map returns to the field). Flags
  0x32E9-0x32EA, never used before, so old saves start with both off.
- **IVs and EVs** in the summary: on the skills page, R shows the next of
  Stats / IVs / EVs and L the previous one (A still cycles). Values are shown
  as numbers.
- **HMs without teaching** were already in place (party menu and walking into
  the obstacle); the quick menu adds Fly from a map.
- **Documentation**: `tools/sfr/se/gen_docs.py` builds `docs/se/pokedex.html`
  from the game data (1,168 species, base stats, abilities, evolutions,
  level-up and teachable moves, wild locations from the tables the game reads).

Prepared checks in mGBA (`new_valor.sav`): summary R/L cycle on Torchic; quick
menu PC opens and closes; Auto Run on; Fly map opens and B returns to the
field. Choosing a Fly destination from the quick menu was not completed (the
test save has no visited Sinnoh towns).

### Next case

1. Fly from the L menu to a visited town on a save that has one (for example
   a Hoenn save after the sixth badge): choose the town and check the arrival
   and the Fly animation with the Pokémon that knows Fly and with one that only
   has the HM.
2. Ask Fossilmaniac06 for the .sav, the patch version and the emulator; replay
   their Oldale/May route from that save.
3. Review the 353 remaining `audit_cover.py` candidates in Johto, Kanto and
   Hoenn by picture, as done for Sinnoh.


## Pass 8: Sinnoh wild additions, quick menu and the two postgame orders (start: d737931bbd, 7 Dec 2026)

Labels: **played** = real play in mGBA; **prepared** = mGBA with a warp hook or
flags/vars set by hand; **source** = read in the code or covered by a unit test.

### Sinnoh: the unused PostGame tables

Owner's decision: add the species of the 124 unused `*_PostGame_Sinnoh` tables
to concrete zones, at the levels each zone already has.

- `tools/sfr/se/sinnoh_wild_additions.py` removes the PostGame tables and puts
  each missing species once, in a zone that fits its habitat. It only replaces
  a slot whose species already repeats in the same table, and keeps that slot's
  levels, so no zone loses a species and no level changes. 84 species: 4 from
  the start (Vespiquen, Munchlax, Purugly, Skuntank, whose pre-evolutions are
  already in Sinnoh) and 80 after the Sinnoh League.
- After the League, `GetCurrentMapWildMonHeaderId` reads a second table for the
  same map (`*_PostLeague_Sinnoh`) when `FLAG_SE_SINNOH_LEAGUE_CLEARED` is set
  and the player is in Sinnoh. 69 maps have one.
- Guard: a wild slot with `SPECIES_NONE` no longer starts a battle.
- Docs: `gen_docs.py` shows the new rows with "After Sinnoh League";
  `verify_docs_wild.py` compares the page with `gWildMonHeaders` in the ROM:
  3,165 rows on both sides, 0 differences in species, map, method or levels.

| Check | Result | Label |
|---|---|---|
| DexNav, Maniac Tunnel | 2 grass species before the League, 3 after (Excadrill) | prepared |
| DexNav, Eterna Forest | 11 before (with Vespiquen), 12 after (Brambleghast) | prepared |
| Eterna Forest encounters before the League | 14 battles: Vespiquen ×2, no Brambleghast | prepared |
| Eterna Forest encounters after the League | 10 battles: Budew ×5, Vespiquen, Buneary, Brambleghast, Cascoon, Wurmple | prepared |

Methods: 75 grass, 6 surf, 3 fishing. Rates: 70 at 5%, 9 at 4%, 2 at 10%,
2 at 15%, 1 at 20%. Levels 46–75 (the zone's own).

| Species | Map | Method | Levels | Rate | Unlock |
|---|---|---|---|---|---|
| Vespiquen | Eterna Forest | grass | 51 | 10% | from the start |
| Munchlax | Route205 North | grass | 53 | 4% | from the start |
| Purugly | Route222 | grass | 66 | 5% | from the start |
| Skuntank | Route214 | grass | 58 | 5% | from the start |
| Simisage | Route205 North | grass | 53 | 4% | after the Sinnoh League |
| Simipour | Lake Valor | grass | 68 | 5% | after the Sinnoh League |
| Musharna | Route211 East | grass | 62 | 5% | after the Sinnoh League |
| Excadrill | Maniac Tunnel | grass | 59 | 5% | after the Sinnoh League |
| Throh | Mt Coronet 1F Tunnel Room | grass | 65 | 5% | after the Sinnoh League |
| Sawk | Route226 | grass | 73 | 5% | after the Sinnoh League |
| Scolipede | Route221 | grass | 62 | 5% | after the Sinnoh League |
| Basculin Red Striped | Route210 North | surf | 56–67 | 5% | after the Sinnoh League |
| Maractus | Trophy Garden | grass | 57 | 5% | after the Sinnoh League |
| Tirtouga | Iron Island B1F Right | grass | 62 | 5% | after the Sinnoh League |
| Archen | Mt Coronet 5F | grass | 66 | 4% | after the Sinnoh League |
| Garbodor | Stark Mountain Room2 East | grass | 74 | 5% | after the Sinnoh League |
| Duosion | Route211 West | grass | 54 | 5% | after the Sinnoh League |
| Swanna | Lake Valor | surf | 56–67 | 5% | after the Sinnoh League |
| Emolga | Route209 | grass | 55 | 5% | after the Sinnoh League |
| Amoonguss | Route212 North | grass | 58 | 5% | after the Sinnoh League |
| Ferrothorn | Route229 | grass | 71 | 5% | after the Sinnoh League |
| Stunfisk | Route212 South | grass | 58 | 5% | after the Sinnoh League |
| Mienfoo | Route210 North | grass | 61 | 5% | after the Sinnoh League |
| Golurk | Turnback Cave Room2 | grass | 59 | 5% | after the Sinnoh League |
| Vullaby | Route227 | grass | 74 | 5% | after the Sinnoh League |
| Larvesta | Stark Mountain | grass | 74 | 5% | after the Sinnoh League |
| Diggersby | Sendoff Spring | grass | 65 | 5% | after the Sinnoh League |
| Fletchinder | Route210 South | grass | 57 | 5% | after the Sinnoh League |
| Pyroar | Route225 | grass | 73 | 5% | after the Sinnoh League |
| Pangoro | Route215 | grass | 57 | 5% | after the Sinnoh League |
| Espurr | Route202 | grass | 47 | 5% | after the Sinnoh League |
| Spritzee | Route224 | grass | 74 | 4% | after the Sinnoh League |
| Malamar | Mt Coronet Outside North | grass | 65 | 5% | after the Sinnoh League |
| Barbaracle | Route213 | grass | 58 | 5% | after the Sinnoh League |
| Dragalge | Route220 | fishing (good rod) | 51–59 | 20% | after the Sinnoh League |
| Clauncher | Pastoria City | fishing (super rod) | 67–75 | 15% | after the Sinnoh League |
| Heliolisk | Route222 | grass | 67 | 4% | after the Sinnoh League |
| Tyrunt | Iron Island B3F | grass | 63 | 5% | after the Sinnoh League |
| Amaura | Iron Island B1F Left | grass | 62 | 5% | after the Sinnoh League |
| Hawlucha | Mt Coronet Outside South | grass | 65 | 5% | after the Sinnoh League |
| Dedenne | Fuego Ironworks | grass | 60 | 5% | after the Sinnoh League |
| Carbink | Wayward Cave 1F | grass | 55 | 5% | after the Sinnoh League |
| Pumpkaboo Average | Lost Tower 4F | grass | 56 | 5% | after the Sinnoh League |
| Noivern | Oreburgh Gate B1F | grass | 51 | 5% | after the Sinnoh League |
| Oricorio Baile | Valley Windworks | grass | 52 | 5% | after the Sinnoh League |
| Komala | Route208 | grass | 55 | 5% | after the Sinnoh League |
| Greedent | Route205 South | grass | 52 | 4% | after the Sinnoh League |
| Corviknight | Iron Island 1F | grass | 62 | 5% | after the Sinnoh League |
| Dottler | Route204 | grass | 49 | 5% | after the Sinnoh League |
| Dubwool | Verity Lakefront | grass | 46–47 | 5% | after the Sinnoh League |
| Drednaw | Route203 | surf | 56–67 | 5% | after the Sinnoh League |
| Carkol | Route207 | grass | 49 | 5% | after the Sinnoh League |
| Sandaconda | Route228 | grass | 74 | 5% | after the Sinnoh League |
| Cramorant | Route222 | surf | 62–73 | 5% | after the Sinnoh League |
| Barraskewda | Lake Acuity | surf | 56–67 | 5% | after the Sinnoh League |
| Toxtricity Amped | Fuego Ironworks | grass | 62 | 5% | after the Sinnoh League |
| Centiskorch | Stark Mountain Room1 | grass | 73 | 5% | after the Sinnoh League |
| Polteageist Phony | Old Chateau Dining Room | grass | 53 | 5% | after the Sinnoh League |
| Hatterene | Route218 | grass | 62 | 5% | after the Sinnoh League |
| Grimmsnarl | Route214 | grass | 57 | 5% | after the Sinnoh League |
| Falinks | Route206 | grass | 55 | 5% | after the Sinnoh League |
| Eiscue Ice | Route216 | grass | 64 | 5% | after the Sinnoh League |
| Indeedee M | Valor Lakefront | grass | 60 | 5% | after the Sinnoh League |
| Dracovish | Route212 North | surf | 56–67 | 5% | after the Sinnoh League |
| Arctovish | Lake Acuity | fishing (super rod) | 67–75 | 15% | after the Sinnoh League |
| Duraludon | Sinnoh Victory Road 1F Room1 | grass | 72 | 5% | after the Sinnoh League |
| Drakloak | Turnback Cave Room3 | grass | 66 | 5% | after the Sinnoh League |
| Maushold Three | Route201 | grass | 46–47 | 5% | after the Sinnoh League |
| Dolliv | Route204 | grass | 49 | 5% | after the Sinnoh League |
| Naclstack | Oreburgh Mine B1F | grass | 48 | 5% | after the Sinnoh League |
| Kilowattrel | Route230 | grass | 71 | 4% | after the Sinnoh League |
| Mabosstiff | Route217 | grass | 64 | 5% | after the Sinnoh League |
| Grafaiai | Route229 | grass | 73 | 5% | after the Sinnoh League |
| Brambleghast | Eterna Forest | grass | 52 | 10% | after the Sinnoh League |
| Toedscool | Route227 | grass | 73 | 4% | after the Sinnoh League |
| Klawf | Iron Island B2F Right | grass | 63 | 5% | after the Sinnoh League |
| Espathra | Mt Coronet 3F | grass | 65 | 5% | after the Sinnoh League |
| Tinkaton | Mt Coronet 5F | grass | 66 | 4% | after the Sinnoh League |
| Revavroom | Iron Island B2F Left | grass | 63 | 5% | after the Sinnoh League |
| Orthworm | Mt Coronet 6F | grass | 66 | 5% | after the Sinnoh League |
| Glimmet | Stark Mountain Room2 West | grass | 74 | 5% | after the Sinnoh League |
| Houndstone | Lost Tower 5F | grass | 57 | 5% | after the Sinnoh League |
| Flamigo | Lake Valor | grass | 66 | 5% | after the Sinnoh League |
| Dipplin | Sinnoh Victory Road 2F | grass | 69 | 5% | after the Sinnoh League |


Open: none of the PostGame species is left out. Sneasler, Deerling and the
other species that were already somewhere in Sinnoh keep their place.

### L button quick menu (mGBA, `t_new` hook ROM)

| Test | Result | Label |
|---|---|---|
| FLY to a visited town (Jubilife, Pastoria) | Map opens on Sinnoh; landing in front of the Pokémon Center; the player moves afterwards | prepared (visited flags set) |
| FLY cancelled with B | Back on the field in Pastoria, control kept | prepared |
| Another region | Fly map stays on the current region (L/R does not switch), same as the party menu | prepared |
| No Fly user (`f9.sav`, early Hoenn) | FLY is not listed: PC BOXES / AUTO RUN / INF. REPEL / EXIT | played save, prepared boot |
| FIELD MOVES → Fly, same save | Same map; B returns to the party list (unchanged); Pastoria landing identical | prepared |
| Same conditions in both paths | `SE_CanQuickFly` uses `IsFieldMoveUnlocked`, `FindFieldMoveUser` and `SetUpFieldMove_Fly`, the party menu's own checks | source |
| PC in a town (Jubilife), and on the Safari Zone map with no Safari game running | Storage menu opens | prepared |
| PC in the Battle Frontier, Trainer Hill, Safari Zone | "The PC can't be reached from here." | prepared (Safari state set in `sActiveSafari`) |
| PC in the Union Room | Refused by `InUnionRoom()` | source (warping there without a link shows the communication error) |
| PC in the cable club rooms | The L menu cannot open: these rooms run `CB1_OverworldLink`, which does not read field input | source |
| AUTO RUN and INF. REPEL on, in-game save, reload | Both still ON in the menu and in flags 0x32E9/0x32EA; 16 frames of input move 2 tiles (running) | prepared |
| Both off | Flags 0; 16 frames move 1 tile (walking) | prepared |
| Summary L/R | Stats / IVs / EVs cycle | prepared (pass 7) |

### The two postgame orders after the Johto League

State for both: `new_valor.sav` with `FLAG_SYS_GAME_CLEAR`,
`FLAG_SE_JOHTO_LEAGUE_CLEARED` and `VAR_SE_JOHTO_ARRIVAL` = 2 set by hand; the
trips were sailed in the game, with the step counter moved forward to the end.

**Sinnoh first (prepared):**
1. Olivine sailor before the ticket: Slateport / Vermilion / EXIT (no Canalave).
2. Prof. Birch in Littleroot: "champion of Johto" speech, Canalave Ticket to
   the Key Items pocket, `FLAG_SE_RECEIVED_CANALAVE_TICKET` set; he names the
   three ports and says Kanto will wait.
3. Slateport ferry: Lilycove / Olivine / Vermilion / Canalave / EXIT. S.S.
   Tidal "bound for Canalave City"; arrival message; exit sailor; Canalave
   dock with Dawn's welcome (`VAR_SE_SINNOH_ARRIVAL` = 2).
4. Canalave sailor: Slateport / Olivine / Vermilion / EXIT. Back to the
   Slateport harbor, control kept.

**Kanto and Sevii first (prepared):**
1. Olivine sailor: Vermilion. S.S. Aqua, `FLAG_SE_KANTO_INITIALIZED` set when
   boarding; arrival at Vermilion; Oak's welcome and the Kanto starter
   (`VAR_SE_KANTO_ARRIVAL` = 2).
2. Bill at the Sea Cottage: Rainbow Pass.
3. Vermilion sailor: Slateport / Olivine / Sevii Islands / EXIT (Canalave hidden
   without the ticket). S.S. Aqua back to the Slateport harbor, control kept.

**Unit tests (`test/se_postgame_routes.c`, source):** before the Johto
League only Olivine and Slateport are linked; both orders open the same routes;
Canalave needs Birch's ticket from every port; Canalave links back to
Slateport, Olivine and Vermilion; the route stays open after arrival even if
the ticket leaves the Bag; the port card says "Ask Prof. Birch".

**Pokénav hints (source):** the Sinnoh page says "Ask Prof. Birch at his
Littleroot lab for the Canalave Ticket" until the ticket, then "Sail to
Canalave, then visit Prof. Rowan"; the Kanto page says "Meet Prof. Oak at
Vermilion Harbor" until the starter; the Sevii page asks for Bill's pass.
Each hint reads `SeIsShipRouteOpen`, the same function as the sailors, so the
two cannot disagree. Not opened in mGBA in this pass.

Note: on the first S.S. Tidal trip from Olivine to Slateport, Scott's scene
plays because the test save never met him. That is the vanilla scene.

### Static tools

| Tool | Result |
|---|---|
| `make check-se` | 0 problems |
| `npc_audit.py` | 0 confirmed for removal; 26 doubtful (unchanged) |
| `audit_void.py` | 0 |
| `audit_scripts.py` | 85 lock-end, 9 flag-never-set: same list as pass 7, no new S1/S2 |
| `audit_cover.py` | Same candidates; Johto, Kanto and Hoenn still to review |
| `make check TESTS="SE"` | 25/25 pass (new: 4 postgame route tests) |

No new S1/S2 found in this pass.

### Open

- Fossilmaniac06 (My Boy freeze at Oldale / after May; stray margin tiles):
  open, needs their .sav, patch version and emulator settings.
- Raja's Eterna house and mart: open until he says what is wrong.
- Galactic HQ stepped black edges: closed. The owner confirms the black bands
  are intentional, to separate the rooms.
- `audit_cover.py` candidates in Johto, Kanto and Hoenn: closed by the owner.
  These maps come from the original games or finished ports; only reviewed again
  if a player reports a hidden player.
- 85 scripts ending without `release` (cosmetic, NPCs stay frozen until the
  map reloads).

### Next case

1. Play both postgame orders from a real Johto League save instead of a
   prepared one, opening the Pokénav world map at each step.
2. Fossilmaniac06's save, when it arrives.

## Pass 9: bridges, cycling roads, namebox and reports (7 Dec 2026, evening)

Labels as in pass 8 (played / prepared / source).

| Change | Check | Label |
|---|---|---|
| Route 210 North: planks moved to the top layer (Celestic tileset), the upper level raised from elevation 5 to 6, the path under the vertical bridge lowered to 3 | Walking, cycling and surfing over and under the three bridges: on top the player shows, underneath the bridge covers the player; from the path or the grass ledge the player can no longer climb onto the bridge | prepared |
| Route 215: same tileset; the bridge cells with no crossing under them are top-only now | Under the vertical bridge the player is hidden; from the side ground the player cannot step onto it | prepared |
| Route 206: Cycling Road tiles on the top layer; cyclist James set to the road's elevation; the honey tree moved off the bridge to (8,53) | Walking across under the road: hidden | prepared |
| Route 208: planks on the top layer (Mauville Sinnoh tileset) | On top: visible; surfing under: hidden | prepared |
| Route 206 gates: no bicycle, no entry ("Excuse me! Wait up, please!" + "No pedestrians..."), from both gates; with a bicycle the player is put on it and cannot get off until the other gate | No-bike stop at both gates; ride from the north gate to the south gate; flag and var cleared on exit; entry from the south side puts the player back on the bike | prepared |
| Kanto Cycling Road (Routes 16-18): the dismount check ignored the Kanto flag, so the bike could be put away on Route 17 | Gate stop without a bike; with one, forced onto the bike, "You can't dismount your BIKE here."; Route 17 pulls the bike downhill (Mach Bike too now); Route 18 gate sets and clears the state both ways | prepared |
| Fly, Teleport, Dig and whiteout clear the cycling-road state | | source |
| Fly map: the Battle Frontier red box only on the Hoenn map | Sinnoh fly map without the box | prepared (Hoenn: source) |
| Honey trees: new sprite (`OBJ_EVENT_GFX_SE_HONEY_TREE`, 16 trees) | Route 208 tree | prepared |
| Sinnoh Pokémon Centers (17): the door warp the town uses is now the tile in line with the nurse (Raja) | Sandgem: the player enters on (7,8) | prepared |
| Eterna herb shop: the clerk stood on the counter; now behind it, facing down | | prepared |
| Namebox: "{TEXT_COLORS ..}Name:{TEXT_COLORS ..} " at the start of a message or after \p becomes the namebox above the text box; after \n or \l it stays inline (two speakers on one page); no prefix, no box; Birch's intro has no name now | Prof. Birch in his lab | prepared |

Tests: `make check-se` 0 problems; `npc_audit.py` 0 / 26 doubtful; SE tests 25/25.

Open from this pass:
- Other Sinnoh maps with bridge cells drawn under the player: Route 207, Route 211 West, Route 225 and part of Sunyshore (found by script, not checked in the game).
- Match call (Pokénav) texts keep their inline names.

## Pass 10: the other Sinnoh bridges, HMs and Fly (7 Dec 2026, night)

All checks in mGBA are **prepared** (warp hook, flags, party and Bag edited in RAM).

### Bridges: checked before changing anything

| Map | Before | Change | After |
|---|---|---|---|
| Route 207 | Walking east-west under the stairs bridge, the player was drawn on the planks | Top-layer copies of the three plank metatiles (Jubilife tileset 0x3E0-0x3E2) on the bridge cells only; the originals stay for Route 205 North | Under: hidden, and the player under the bridge stays on rows 20-23 (cannot reach the top); on top: visible on foot and on the Mach Bike |
| Route 211 West | Both bridges cross a river that cannot be surfed; nothing passes under | none | Walking across: visible |
| Route 225 | Under the bridges at (22-23, 52-53), (9-10, 71-72) and (27-28, 71-72) the player was drawn on top; the horizontal bridges at rows 66-67 and 75-76 were already correct; the side bridge at x 15-16 rows 52-63 let the player step onto it from the ground beside it | Top-layer copies of 0x25E/0x25F (Valor tileset 0x3E0/0x3E1) on the crossing cells; the side bridge made top-only (elevation 4); Kubfu, which stands on it, moved to elevation 4 | Under: hidden at the three crossings; from the ground the side bridge is blocked; on top: visible |
| Sunyshore | Under the walkways the player was already hidden, except on the bottom railing row (0x21F) | 0x21F to the top layer (used only at elevation 4 and on bridge cells) | Under: hidden all the way; on top: visible |

The plank tiles have a few transparent pixels on their edge, so a couple of pixels of hair can show under a bridge. That is in the tile art.

### HMs

- `P_CAN_FORGET_HIDDEN_MOVE` is TRUE: HMs are forgotten or replaced like any move (also level-up, evolution and in battle).
- mGBA: TM85 on a Mewtwo with four moves; it forgot Rock Smash (HM06) for Dream Eater.

### Fly

- One rule for FIELD MOVES and the L menu: HM02 in the Bag, the Fly badge, and a party Pokémon that knows Fly or can learn it. The map rules of `SetUpFieldMove_Fly` stay (no Fly indoors).
- mGBA:
  - Pidgeot that does not know Fly, HM02, badge: L menu FLY to Pastoria, and FIELD MOVES → Fly to Hearthome. Both landed and the player moved.
  - Without HM02 (a Mewtwo that knows Fly): no FLY in the L menu and no Fly in FIELD MOVES.
  - Without the badge: no FLY in either.
  - Without a compatible Pokémon: no FLY in either.
  - Inside the Hearthome Pokémon Center with everything else met: no FLY.
- Hoenn fly map from Slateport: the Battle Frontier red box is there.

### Cycling-road state, the ways out checked in pass 9 only in the code

On Route 206 or with the state set by hand, then:
- Fly from Route 206 to Eterna: flag and var cleared, player on foot.
- Teleport: cleared.
- Dig in Rusturf Tunnel (the same reset as the Escape Rope): cleared.
- Whiteout after a wild battle: cleared.

### Open

- Teleport from Sinnoh goes to the last Pokémon Center used, even in another region (seen with a test save that last healed in Petalburg). This is how the game works now; the user decides.

## Pass 11: Teleport by region, PokéNav names, Sinnoh honey trees (7 Dec 2026, night)

In mGBA: **prepared** means the warp hook, vars or a test save were used; nothing here was played from a fresh file.

### Teleport outside battle (closes the open point of pass 10)

- Each region keeps the last Pokémon Center used in it (`VAR_SE_HEAL_KANTO`, `_JOHTO`, `_HOENN`, `_SINNOH`, 0x504B-0x504E, set where the last heal location is set). Teleport outside battle goes there.
- No Center used yet in the region: "There's no Pokémon Center to return to in this region yet." and the player stays.
- Older saves: the four vars are 0, so the old last heal location is used when it is in the current region.
- mGBA (prepared, new_valor save, heals at the real nurses):
  - In Sinnoh with Petalburg as last heal: the warning.
  - After healing in Hearthome: Teleport from Valor Lakefront asked "Hearthome City?" and landed there.
  - In Hoenn (Route 102) with Hearthome as last heal: the warning. After healing in Slateport: Teleport landed in Slateport.
  - Back in Sinnoh: landed in Hearthome.
  - Saved in game, reloaded: Sinnoh → Hearthome, Hoenn → Slateport.
  - Older save (Hoenn, vars at 0): Teleport offered Oldale Town and landed there.
- Source only, not tested again: Teleport in battle and the whiteout respawn (code unchanged).

### PokéNav calls

- The call names stay inside the text, in colour, as the user asked. No namebox for calls; nothing changed.

### Honey trees compared with DPPt (21 trees there)

| Tree | Id | Before | Now |
|---|---|---|---|
| Route 207 | 4 | missing | (13,5), north of the slope, by the way up to Route 206 |
| Route 210 South | 7 | missing | (35,57), below the Café Cabin |
| Route 210 North | 8 | missing | (91,22), below the move tutor's house, through the tall grass |
| Route 211 (Celestic side) | 20 | missing | (27,21), east of the tall grass |
| Route 212 South | 21 | missing | (123,13), west of the Pastoria side |
| Route 218 | 13 | missing | (12,14), east of the Canalave gate |
| Route 212 North | 9 | (18,50) in the Pokémon Mansion garden | (5,15), the small enclosure west of the Hearthome gate |
| Route 213 | 10 | (44,30) on the beach | (11,21), the clearing south of the Pastoria gate, from the west end of the beach |
| Route 214 | 11 | (19,45) mid-route | (21,81), the south end, north of the way to Valor Lakefront |
| Valor Lakefront | 20 | a tree (not in DPPt) | removed: the object stays as a hidden placeholder (flag `FLAG_SYS_GAME_CLEAR`) so the local ids of Barry and the TM85 ball do not move for saves made on that map |

The other twelve (205 South and North, 206, 208, 209, 215, 221, 222, Floaroma Meadow, Valley Windworks, Eterna Forest, Fuego Ironworks) already matched the DPPt descriptions. Every tree object has the elevation of its cell.

A save that had honey on the old Valor Lakefront tree (id 20) now has it on the Route 211 tree.

mGBA (prepared):
- Route 207: the tree is drawn; without Honey it says "There is a sweet scent in the air…" and ends. With the tree id set to 4 and a day passed: "A wild Heracross appeared…" and the battle (Lv 49).
- 210 South, 210 North, 211, 212 South, 213, 214, 218, 212 North: the tree is drawn at its cell. Valor Lakefront: no tree.

### Honey: how it works in this ROM

- Sold by the Floaroma Meadow man for ₽100 (see below). Also found as hidden items: Floaroma Meadow ×6, Old Chateau dining room, Lost Tower 2F.
- Slather a tree; after the day changes, the tree gives a wild battle: Beautifly, Dustox, Wormadam, Combee, Vespiquen, Ambipom, Heracross or Mothim at Lv 45-55, Munchlax 1%. Only one tree holds honey at a time.

### Honey seller (asked by the user after the first push of this pass)

- The Floaroma Meadow man explains the trees, then opens a shop that sells only HONEY, as in DPPt. Sinnoh is visited after its story, so the old "Help! These people want to take all my HONEY!" branch (grunts still there) could never run; it is removed.
- HONEY costs ₽100 (the DPPt price; the expansion's Gen 8+ price was ₽900). It sells back for ₽50.
- mGBA (prepared, new_valor save): bought two jars (₽3000 → ₽2800), left the shop, slathered the Floaroma Meadow tree (tree id 16 set).

## Pass 12: honey trees after the owner's map changes (7 Dec 2026, night)

The owner moved the honey trees to their DPPt spots and edited several Sinnoh maps (commit fea44230de, saved with Porymap: the `type` and `floor_number` fields were dropped; the build reads the maps the same).

Checked for each of the 21 trees (`/tmp/pg/honeycheck.py`, then mGBA):

- Top layer over the tree picture (the 32x48 picture covers half a cell left and right and the two cells above): none of the 21 is covered.
- Elevation: on Routes 205 North, 205 South and 208 the tree kept elevation 4 from its old cell while the new cell is 3. Elevation 4 draws over the top layer and over a player at elevation 3, so a player standing in front had the tree drawn over the head. Set to 3, the elevation of the cell. The other 18 already matched.
- Every tree can be reached from at least three sides.

mGBA (prepared, warp hook): for each tree, the player one cell behind it (hidden by the tree, as behind a normal tree) and one cell in front (drawn over the tree's base). All 21 correct after the fix, including the three changed ones.

## Pass 13: blizzard, battle text colours, PokéNav call names (8 Dec 2026)

In mGBA: **prepared** = warp hook, flags or a test-only wild battle hook; nothing played from a fresh file.

### Route 217 blizzard

- The blizzard had 32 one-flake sprites since the Route 217 lock (64 flakes took every sprite slot and a trainer's "!" never appeared). Now each of the 32 sprites is a 32x32 picture with four flakes (`graphics/weather/blizzard.png`, one sprite sheet shared by all), so about 128 flakes fall with the same 32 sprites. The sheet is freed when the snow ends.
- Route 216 and Acuity Lakefront (heavy snow) and Snowpoint are unchanged.
- mGBA (prepared, Route 217): flakes thick on screen, 45 of 64 sprites in use; Skier Colin sees the player, the "!" shows, he walks up, talks and the battle starts; a wild battle and back: the blizzard returns.

### Trainer texts in battle

- Field texts colour the speaker's name with `{TEXT_COLORS ..}` for the namebox. When the same text is a defeat text shown in battle, the battle text box drew the colours of the field palette: white boxes behind the words, red and blue letters (Route 37 twins).
- The battle string copy now drops colour codes (COLOR, HIGHLIGHT, SHADOW, COLOR_HIGHLIGHT_SHADOW, TEXT_COLORS) from the texts it inserts; the name stays as plain text.
- mGBA (prepared): Ann & Anne on Route 37 after the battle: "Ann & Anne: Nnn… A little too strong." in the normal battle colours.

### PokéNav calls

- The call window palette had black in the slots the names use, so "Mr. Stone:" was a black smudge. Slots 4-9 now hold the message box's red, green and blue with their shadows.
- mGBA (prepared, flags for Match Call and Mr. Stone): "Mr. Stone:" in green, the rest in the normal dark text.

### Open

- Debug menu: the normal `make` build keeps the overworld debug menu (R + START); the owner wants it kept.

### Battle background blends on the Sinnoh snow background (added after the user's report: Route 217)

- Moves and weather that tint the battle background (Giga Drain's green, the snow weather's blue) blend BG palettes 1-3. Emerald's backgrounds only use palettes 2-3, but the Sinnoh snow background also uses palette 4, so a third of it kept its colours and showed as grey-purple blocks.
- The background mask now covers palettes 1-4 (`GetBattlePalettesMask` and the complex blend in `battle_anim_normal.c`).
- mGBA (prepared, Route 217 tall grass, test-only wild battle hook): Giga Drain turns the whole background green; the "It's snowing!" animation after the send-out tints the whole background.
- The sparkles of the snow weather animation are the expansion's own; not changed.

## Pass 14: Hoopa in the Embedded Tower, lamp lights under the player (8 Dec 2026)

### Embedded Tower

- The tower was an empty room (its Rayquaza was hidden because Rayquaza lives on Sky Pillar). The owner asked for a legendary that fits it.
- Hoopa moved there from Mt. Pyre 6F: its rings join distant places, like the tower that the Route 47 sage says joined the sky, the land and the sea. Same script, level 70 and flag (`FLAG_SE_LEG_HOOPA`), so a save that already caught it does not see it again; like the other added legendaries it appears after the Sinnoh League. Hoopa was the last object of Mt. Pyre 6F, so no other local id moves. `dexfill_plan.py` and `dexfill_pos.json` updated.
- The sage adds: "Lately, people say a golden ring floats in there… Who knows where it leads?"
- mGBA (prepared, `FLAG_SE_SINNOH_LEAGUE_CLEARED` set): Hoopa at the back of the tower (14,8); talking to it starts the Lv 70 battle. Mt. Pyre 6F: no Hoopa.
- Still not obtainable anywhere: Genesect and Ogerpon.

### Lamp lights

- The night glow of lamps and lanterns (`LIGHT_TYPE_BALL` and the other round lights) had OAM priority 1, above the player. It now has priority 2 with the lowest subpriority, so the player, the follower and NPCs are drawn over it. Violet City and Ecruteak City hold all 40 of these lights.
- mGBA (prepared, Violet City at 22:00): next to the lanterns at (28,14) and (32,14) the player and the follower are drawn over the glow.

## Pass 15: Pastoria City window lights (8 Dec 2026)

- The owner redrew the Pastoria house windows (commit d691f16f73): the glass tile 0x2D0 of metatiles 0x247, 0x24B, 0x24C, 0x255 and 0x256 moved from palette 0 to palette 8 (colour 10, light blue).
- Night lights in the Lilycove Sinnoh tileset come from `08.pla` (palette 8, colour 2) and `09.pla` (palette 9, colours 9-11). Colour 10 of palette 8 is used only by that glass tile, so it is added to `08.pla`: the new glass lights up at night.
- Colour 2 of palette 8 is the glass of the other Pastoria buildings, but in these houses it was also the lavender band at the bottom of the wall, which lit up yellow at night. Tiles 0x233, 0x240, 0x250, 0x242 and 0x252 (used only by the house metatiles 0x245-0x257) now draw that band with colour 15 of palette 8, which held an unused orange and now has the same lavender (172,189,246). By day nothing changes; at night only the glass is lit.
- mGBA (prepared, Pastoria at 12:00 and 22:00): by day the houses look as the owner drew them; at night the window glass is yellow and the wall band dark, on the houses at (24-27,19-22) and (36-39,31-34).

## Pass 16: quality-of-life requests from zztung11 and ModernSilver1 (8 Dec 2026)

### Block 1: TM, egg and tutor moves from the summary screen

- START on the moves page still opens the free level-up relearner. SELECT now cycles LEVEL MOVES → EGG MOVES → TM MOVES → TUTOR MOVES (lists with no entries are skipped). The title of the left window names the list; the bottom window explains the highlighted entry.
- TM MOVES: every TM/HM the species can learn. Moves taught by a TM in the Bag are in black and go through the normal confirm/replace flow; missing TMs and moves already known are grey ("TM01 is not in your BAG.", "already knows this move"). TMs are reusable (`I_REUSABLE_TMS`), so nothing is consumed, as before.
- EGG MOVES: the egg moves of the first stage of the species, for reference. There is no egg-move service in the game, so the window explains breeding at the Day Care and the entries cannot be selected.
- TUTOR MOVES: the moves of the game's tutors (`src/data/se_move_tutors.h`, made by `tools/sfr/se/gen_tutor_table.py` from the tutor scripts: 23 tutors, 78 offers). A tutor can be used from the summary once the player has talked to it (`se_tutor_met` at the start of each tutor script; bits in `VAR_SE_TUTORS_MET_LO/HI` 0x504F/0x5050, the Frontier tutors use their own met flags). The window gives the place and the price, or what is missing: "Talk to the tutor at … first", "taught already (only once)", "only to a very friendly POKéMON", "(not enough)", "(you have N BP)". When a move has several tutors, the one that can teach it now is shown.
- Payment: shards, Poké Doll and BP are taken, and once-only lessons marked, only after "learned X!" (`UIEndTask`, `gSpecialVar_Result`). Cancelling at the YES/NO, at "Stop trying?" or with B on the replace screen keeps everything.
- Found and fixed while testing: the Sinnoh tutors (Route 212, Snowpoint, Survival Area shards, Route 228 ultimate moves, Route 210 Draco Meteor) open the box through `MoveTutor_EventScript_OpenBox`, which `make_tutors.py` did not recognise, so their moves were missing from the teachable learnsets and nobody could learn Draco Meteor, Frenzy Plant, Sucker Punch, Knock Off… from them. The helper now also looks for that call.
- Two Island's relearner now resets the list to level-up moves (the summary screen may leave another list selected); Fallarbor and the generic relearner already did.

mGBA results (prepared saves: a new game with the party and Bag set by a test-only start, the summary opened from the party menu):

| Case | Result |
| --- | --- |
| Pikachu Lv100, TM23 Iron Tail in the Bag | black, "TM23 is in your BAG. Ⓐ Teach it"; YES → four moves → "Should a move be deleted?" NO → "Stop trying?" YES → not learned, TM still in the Bag; then taught over Light Screen, list rebuilt with Iron Tail grey |
| Missing TM (TM01, TM32) | grey, "is not in your BAG", A does nothing |
| Move already known (Thunderbolt) | grey, "Pikachu already knows this move" |
| Incompatible Pokémon (Magikarp, knows its level moves) | no "START RELEARN" prompt; incompatible TMs never listed |
| Tutor met (Silph Thunder Wave, Mauville Rollout) | black, "SILPH CO. 2F: free", "MAUVILLE CITY: free, only once" |
| Tutor not met (Counter, Mimic, Metronome…) | grey, "Talk to the tutor at CELADON DEPT. STORE first." |
| Rollout cancelled at the replace step | not learned, `FLAG_MOVE_TUTOR_TAUGHT_ROLLOUT` still 0; taught over Discharge → flag 1, the entry turns grey |
| Snorlax, Rollout already taught, Survival Area not met | "MAUVILLE CITY: taught already (only once)" |
| Shard tutor, Route 212 met, 2 Red 6 Blue | Ice Punch "2 Red, 6 Blue Shards"; confirm "The shards shown will be paid."; cancelled with NO and with B on the replace screen → shards kept; taught → shards gone, Fire Punch "(not enough)" |
| BP tutor, 30 BP | Mega Punch "24 BP"; Counter "BATTLE FRONTIER (you have 30 BP): 48 BP"; cancelled with B on the replace screen → BP kept; taught → Seismic Toss (24) turns grey |
| Draco Meteor (Route 210 met), Dragonite friendship 50 / 255 | "only to a very friendly POKéMON" / "ROUTE 210 HOUSE: free" |
| Played: talking to the Mauville Rollout tutor | `VAR_SE_TUTORS_MET_LO` 0 → 2 |

Source checks: `make check-se` 0 problems; `npc_audit.py` 0 / 26 doubtful; `make check TESTS="SE"` 30/30 (new `test/se_move_lists.c`: 5 tests for TM, egg, tutor met/used, shard/BP price, Sinnoh teachables and friendship).

### Block 2: four favourite key items on SELECT

- Control chosen: SELECT stays the only button. With one favourite it is used at once, exactly as before. With two or more, SELECT opens a small window (top right) with the four slots, ↑ ← → ↓; one press of the D-pad uses that slot's item, B or SELECT closes it, an empty slot only beeps. SELECT + D-pad held together was discarded: SELECT acts on its press (so it would have to wait for the release), holding a direction walks the player, and two buttons at once are awkward on touch screens. SELECT is otherwise only used on the map for the registered item (the PokéNav map hints, R for DexNav, L for the quick menu and R+START for the debug menu are untouched).
- Slots: ↑ is `gSaveBlock1Ptr->registeredItem`, so a save from before keeps its registered item in the first slot; ←, →, ↓ are `VAR_SE_FAV_ITEM_2..4` (0x5051-0x5053). An item is in one slot at most. Favourites no longer in the Bag are dropped when SELECT is pressed, as the game already did.
- Bag: REGISTER on a key item now shows the four slots ("Register it to which SELECT slot?"); a direction puts the item there, replacing what was in that slot; B goes back. DESELECT (shown for any favourite) empties its slot. The SELECT mark is shown on every favourite.
- The item is used through its field function with `tUsingRegisteredKeyItem`, the same path as the old registered item, so every restriction of the Bag applies (Dad's advice indoors, can't dismount on Cycling Road or rails…).
- Mauville swap: `SwapRegisteredBike` now replaces the old bike in whichever slot holds it.

mGBA results (prepared: new game with the items in the Bag and `registeredItem` set, as an old save would have):

| Case | Result |
| --- | --- |
| Only the Mach Bike registered (old save) | SELECT mounts it at once (avatar flags 0x21 → 0x22), no window |
| Bag: REGISTER Old Rod → ←, Dowsing Machine → → | slot window shown, SELECT marks on the three items |
| SELECT with three favourites | window ↑ Mach Bike, ← Old Rod, → Dowsing Machine, ↓ ----- |
| ↓ (empty) | beep, window stays |
| ← facing water on Route 103 | Old Rod cast, fishing starts |
| → | "The ITEMFINDER's shaking wildly!" |
| ↑ | Mach Bike mounted; again ↑ dismounts |
| REGISTER Super Rod → ← | replaces the Old Rod (no mark on it any more) |
| DESELECT Dowsing Machine | slot → empty again |
| In-game SAVE, restart, CONTINUE, SELECT | ↑ Mach Bike, ← Super Rod, → -----, ↓ ----- |
| Indoors (Brendan's house): ↑ bike, ← rod | Dad's advice "there's a time and place…" for both |
| B in the window | closes, the player can move |

Source checks: `make check TESTS="SE"` 33/33 (new `test/se_favourites.c`: old registered item in slot ↑, one slot per item / replace / remove, the Mauville bike swap keeps the slot).

### Block 3: Rydel's errands and the Combined Bike

- Rydel still gives the Mach or Acro Bike and swaps them; the player carries one bike at a time.
- From the next visit on, Rydel asks for two tests, one per bike, in any order. The player may swap bikes between them:
  - Mach Bike: the Cycling Road challenge on Route 110 (the gatehouse only starts it on the Mach Bike) in under a minute. Checked in `FinishCyclingRoadChallenge`.
  - Acro Bike: 20 steps on the white rails of Route 119 (any rail tile, on the Acro Bike). Counted on each step; a bell rings when the test is done.
- Progress is kept in `VAR_SE_RYDEL_BIKE` (0x5054): bit 0 = tests given, bit 1 = Mach test, bit 2 = Acro test, bit 3 = Combined Bike given, bit 4 = Combined Bike in Acro mode, bits 8-15 = rail steps.
- With both tests done, Rydel takes the Mach or Acro Bike in the Bag and gives the Combined Bike (new key item 886, appended so no item id moves). It goes into the old bike's favourite slot. It starts in the old bike's mode. If the bike is in the PC, he asks the player to bring it; nothing changes and he can be asked again later. After the upgrade he only explains the controls, so there is no second bike.
- Combined Bike:
  - Riding uses the normal Mach or Acro code, so the current mode decides speed, slopes, rails and the hops with B (Acro mode).
  - A with nothing in front switches mode with a bell. Talking, signs and Dive still take A first.
  - A switch is refused with a beep on Cycling Road (Route 110 challenge, Routes 16-18 and 206), on rails, on muddy or bumpy slopes, while moving, and during a wheelie.
  - The hook returns without locking the field controls.
- Cycling Road gates (Route 16, Route 18, both Route 206 gates) let the player through with a Mach, Acro, Combined Bike or an older save's Bicycle. `ForcePlayerOntoBike` puts the player on their own bike type (Combined: its mode). Before, it always used the Acro sprite and code.
- Goldenrod (Johto), Cerulean (Kanto) and Eterna (Sinnoh) shops no longer give, lend, swap or upgrade bikes. The clerk or owner only comments on the player's bike: none (pointing to Rydel), a basic bike, or the Combined Bike (`SE_GetPlayerBikeKind`). The Cerulean Bike Voucher exchange is gone. No gate checks the shops' flags any more, except Kanto's for old saves that already have `FLAG_GOT_BICYCLE`.
- Old saves keep whatever bike they have, including a Bicycle from these shops, and its SELECT slot. Rydel offers the tests on the next visit. No earlier Cycling Road record is credited: the test counts from the moment it is given.

mGBA results (prepared starts unless "played"):

| Case | Result |
| --- | --- |
| Save with a Mach Bike registered, vars 0 (as an old save), talk to Rydel | the tests are explained; YES → Mach swapped for Acro; the SELECT slot follows (707 → 708); talking again: reminder + swap |
| Played: Route 119, Acro Bike, errand given | 4 steps on the rail at (18-21,91), a B-hop to the single rail below, then back and forth: 20 steps → var 0x1405 (Acro test done) |
| Played: Route 110 challenge from 3 tiles before the finish, Mach Bike | "0 time(s)… 30.40 seconds" → Mach test done (var 0x1 → 0x3) |
| Mach test first (var 0x3) | "Your CYCLING ROAD run was great! Now the ACRO BIKE test…"; swap still offered |
| Acro test first (var 0x5) | "You rode the rails of ROUTE 119! Now the MACH BIKE test…" |
| Both done, Acro Bike in the Bag | "You passed both tests!" → Combined Bike, Acro Bike gone, var 0x1F (Acro mode), SELECT slot ↑ = Combined Bike |
| Both done, Mach Bike in slot → | Combined Bike in slot →, var 0x0F (Mach mode) |
| In-game save, restart, CONTINUE, talk to Rydel | only the controls explanation, no second bike |
| Combined Bike in Mauville: SELECT, A, B (hold), A, A, walk | MACH → ACRO → MACH → ACRO, then rides normally |
| Combined Bike (Acro mode) on Route 119 rails | rides the rail; A on the rail is refused (stays Acro); B-hop onto the single rail works |
| Route 206 from Eterna's gate with Mach / Acro / Combined | gate lets the player through; on Route 206 the player is on MACH / ACRO / MACH (Combined in Mach mode); A on the road does not switch; Combined rode 12 tiles down the road |
| Route 16 gate (to Routes 16-17) with Mach / Acro / Combined | through the gate, on MACH / ACRO / ACRO (Combined in Acro mode); riding west along Route 16 until a Biker challenged the player |
| Goldenrod shop, no bike | "You don't ride a BIKE either? In HOENN, RYDEL of MAUVILLE gives them to travelers." |
| Cerulean shop, Mach Bike | "Is that your own BIKE? It looks like it rides well!" |
| Eterna shop, Combined Bike | "A COMBINED BIKE by RYDEL? Press A to switch MACH and ACRO, right?" |

Source checks: `make check-se` 0 problems; `npc_audit.py` 0 / 26 doubtful; `make check TESTS="SE"` 37/37, new `test/se_bikes.c` (tests only count after Rydel asks, under a minute, rail steps only on the Acro Bike, upgrade from Mach and from Acro, slot kept, no second bike, no upgrade without the bike).

Not checked in mGBA:
- A full ride of Route 110's Cycling Road and of Route 17 to the end (trainers on the road; riding uses the unchanged bike code).
- The other shop/bike combinations (the same script branches).
- A save made with the release ROM from before this patch: the prepared "old save" has the same layout, with the new vars at 0.

## Pass 17: evolution guide in the Pokédex, Wonder Trade (8 Dec 2026)

### Part 1: evolution guide

- The HGSS Pokédex already had an evolution page. It is the EVO tab, reached from a Pokémon's entry with ◀ ▶ on the D-pad; the tab bar names every page and shows the arrows. Its methods come from the species' evolution tables and conditions. The page is kept and made right for Super Emerald:
  - **Linking Cord.** `GetEvolutionTargetSpecies` (outside the tables) lets the Linking Cord act as a trade, with the same conditions but no trade partner. Trade evolutions now read "Trading or Linking Cord". This is skipped when the table already lists the Cord (Kadabra) and for partner trades (Karrablast/Shelmet), where the Cord does nothing.
  - **Regions.** Only Kanto, Johto, Hoenn and Sinnoh exist here (`GetCurrentRegion`). A condition "in Alola/Galar/Hisui/Paldea" now says "not possible in this game". "Out of Alola"-style conditions are always true here, so they are no longer printed.
  - **Regional forms.** They carry their region ("Raichu (Alola)"), also as pre-evolutions.
  - **Exact values.** Friendship and contest conditions give the number used by the game ("friendship 160+", from the table's argument), instead of "↑friendship".
  - **Discovery.** Unseen Pokémon stay unknown, as in the Pokédex list: "???" and the "?" icon (`HGSS_HIDE_UNSEEN_EVOLUTION_NAMES` TRUE), but their method is always shown. A Pokémon that was not seen cannot be opened from the page.
  - The method column starts after the name as shown, so "???" and the longer regional names line up.
- Changes made by Super Emerald show through the tables: Leafeon and Glaceon by stone, Magnezone and Probopass in New Mauville. The Linking Cord is the one rule outside the tables.

mGBA (prepared: new game with the National Pokédex and some species seen and caught):

| Case | Result |
| --- | --- |
| Tauros | "Tauros has no evolution." |
| Golbat (level + friendship) | "Golbat evolves from ???" (Zubat unseen); "Crobat: Lv↑, friendship 160+." |
| Magneton (level in a place, item) | "Magnezone: Lv↑, in New Mauville." / "Magnezone: Thunder Stone is used." |
| Gloom (branch by item) | "Vileplume: Leaf Stone is used." / "Bellossom: Sun Stone is used."; A on Bellossom opens its entry, B goes back to the list |
| Eevee (8 branches, Super Emerald change) | Leafeon (seen) by Leaf Stone; the seven unseen ones as "???" with the "?" icon and their methods ("Lv↑, friendship 160+, Night."…); Glaceon by Ice Stone |
| Pikachu (regional form) | "Raichu: Thunder Stone is used." / "Raichu (Alola): Thunder Stone is used, not possible in this game." (long line wraps in the smaller font) |
| Onix (trade + held item) | "Steelix: Trading or Linking Cord, holds Metal Coat." / "Steelix: Metal Coat is used." |
| Kadabra | "Alakazam: Trading." / "Alakazam: Linking Cord is used." |
| Sneasel, Tyrogue | "Weavile: Lv↑, Night, holds Razor Claw."; three "Lv↑20, Atk < / > / = Def." lines |
| Alolan Vulpix (FORMS, START) | its own page: "???: Ice Stone is used." |

An older save opens the same page: it only reads the Pokédex flags, with no new data. Not run with a save from the release ROM.

Source checks: `make check-se` 0 problems.

### Part 2: Wonder Trade with the Wonder Pokéfans

- The game text is English only, so the service is called **Wonder Trade**. Five Wonder Pokéfans use the Sinnoh Pokéfan sprite (`OBJ_EVENT_GFX_SINNOH_POKEFAN_M`, with its own palette) in all five regions. Each stands on a free floor tile against a wall, away from the counter, the doors and the other NPCs:

| Pokéfan | Place | Opens | Table grows |
| --- | --- | --- | --- |
| Hoenn | Slateport Pokémon Center (13,4) | after the Oceanic Museum (`FLAG_DELIVERED_DEVON_GOODS`) | any 4 Hoenn badges, in any order; then the League (`FLAG_SYS_GAME_CLEAR`) |
| Johto | Goldenrod Pokémon Center (18,7) | Goldenrod visited (`FLAG_SE_VISITED_GOLDENROD_CITY`) | any 4 Johto badges |
| Kanto | Vermilion Pokémon Center (0,4) | Vermilion visited (`FLAG_WORLD_MAP_VERMILION_CITY`) | any 4 Kanto badges (`FLAG_BADGE09-16_GET`) |
| Sevii | One Island Pokémon Center (18,8) | One Island visited (`FLAG_WORLD_MAP_ONE_ISLAND`) | Seven Island visited (`FLAG_WORLD_MAP_SEVEN_ISLAND`). The Sevii story is FireRed's and is already over in Super Emerald, so the Ruby is never obtained; the first version used `FLAG_GOT_RUBY` by mistake |
| Sinnoh | Jubilife Pokémon Center (0,4) | Jubilife visited (`FLAG_SE_VISITED_JUBILIFE_CITY_SINNOH`) | any 4 Sinnoh badges |

  All of these flags were already in the saves, so an older save opens each Pokéfan as soon as it talks to them.
- **Tables** (`src/se_wonder_trade.c`) are drawn from each region's wild Pokémon:

| Region | Phase 1 | Later phases |
| --- | --- | --- |
| Hoenn | 20 common species, Lv15-24 | +23 (Spinda, Trapinch, Swablu, Kecleon, Tropius…) Lv25-38; then Absol, Feebas, Bagon, Snorunt, Spheal, Relicanth… Lv40-55 |
| Johto | 26 species, Lv45-53 | Larvitar, Skarmory, Sneasel, Smeargle, Miltank… Lv54-62 |
| Kanto | 39 classics, Lv50-56 | Scyther, Pinsir, Tauros, Kangaskhan, Chansey, Dratini… Lv57-63 |
| Sevii | the Alolan Pokémon of Kindle Road and Alolan forms, Lv58-63 | Mimikyu, Jangmo-o, Drampa, the other Oricorio styles… Lv64-70 |
| Sinnoh | 24 species, both Shellos, Lv47-54 | Gible, Munchlax, Mantyke, Sandy and Trash Burmy… Lv55-63 |

  - Every phase unlocked so far can send a Pokémon, the newest one half of the time.
  - Legendary, mythical, Ultra Beast, Paradox and Totem Pokémon are refused by code too. Gift, fossil and story Pokémon are not in the tables (starters, Beldum, Lapras, Eevee, Porygon, Riolu, Rotom, Spiritomb…).
  - The level is the sent Pokémon's level, kept inside the current phase's range.
- **Flow.**
  1. The Pokéfan explains the trade and gives a hint for the region.
  2. The player picks a party Pokémon. Eggs are refused, and so is the last Pokémon able to battle.
  3. "You'll send X. It won't come back. Is that okay?"
  4. The incoming Pokémon is built and checked, and only then does the normal in-game trade scene run. The partner's name and species come from the built Pokémon. The scene registers the Pokédex entry and runs trade evolutions with the game's rules (Everstone, held items, Linking Cord logic).
  5. The turn is recorded only after the scene (`SE_WonderTradeDone`). Cancelling, NO, an egg or the last Pokémon leave the turn and the party as they were.
- **One trade a day per Pokéfan.** Each has its own record (`VAR_SE_WT_DAY_0..4`, `VAR_SE_WT_BATTLES_0..4`, `VAR_SE_WT_FLAGS`):
  - **Clock trades.** A trade made with a working clock stores the day (`gLocalTime.days`). The turn returns on any later date, not after 24 hours. A date set back does not count until it passes that day again.
  - **No clock.** The game cannot tell a frozen RTC from a normal session on the same day. So when the RTC reports an error, or when the player answers "Is your clock stuck?" with YES, the save uses battles: the turn returns after 10 finished battles (wild, scripted or trainer, any outcome including fleeing; `VAR_SE_BATTLES_DONE`, counted in the battle-end callbacks). Once a trade is waiting for the next day the Pokéfan asks this question, and once it is waiting for battles he offers to go back to the clock.
  - **Shared record.** A trade made without a clock always needs its 10 battles, even if the clock works again. A clock trade checked while the save is in no-clock mode also needs 10 battles from that trade. So switching modes, moving the date back or turning the RTC back on never gives an extra trade.
  - The dialogue says when the next trade is possible ("Come back tomorrow" / "after N more battles").

mGBA results (prepared starts; badges 1-8 set by the test start, so Slateport was in phase 2):

| Case | Result |
| --- | --- |
| Slateport before the museum | "I'm a WONDER POKéFAN, but I'm still setting up my trades." |
| Slateport, full trade with Pikachu Lv100 | hint, party, confirmation, trade scene "Bye-bye, Pikachu!" / "LEO sent over Torkoal." → Torkoal Lv38 (top of its phase); "Come back tomorrow" |
| Talk again the same day | "We already traded today. Come back tomorrow!" + the stuck-clock question |
| In-game save, restart, CONTINUE, same day | still "already traded today" |
| Date one day back (`localTimeOffset`) | still blocked |
| One day forward | intro again; a second trade gave Mawile Lv38 |
| B in the party menu, NO at the confirmation, the Egg | "Okay. Come back…", "An EGG? No, no…"; the next talk opens the trade again (turn kept, `VAR_SE_WT_FLAGS` unchanged) |
| Only one Pokémon in the party | "If you sent that one, you'd have no POKéMON left that can battle!" |
| No-clock mode, trade, then back to clock mode | "after 10 more battles" (no free trade from the clock) |
| Battle counter at 9 | "after 1 more battles" (now "1 more battle"). Played: a real wild battle on Route 110, fled → counter 10 → the Pokéfan trades again |
| Slateport used today, Goldenrod | Goldenrod still offers its trade |
| Goldenrod (4 Johto badges), Vermilion (4 Kanto badges), One Island (expanded with the Ruby flag in the first build; now Seven Island visited, covered by the unit test), Jubilife (4 Sinnoh badges) | one real trade each: Miltank, Kangaskhan (from LUNA), Oricorio (ALEX), Snover (KAI), all from the expanded tables; then "already traded today" |

Source checks: `make check-se` 0 problems; `npc_audit.py` 0 / 26 doubtful; `make check TESTS="SE"` 42/42.
- New `test/se_wonder_trade.c` covers:
  - valid tables and level ranges that do not overlap;
  - Slateport's three phases with badges out of order;
  - the other unlocks;
  - nine and ten battles;
  - another Pokéfan free on the same day;
  - switching back to the clock;
  - eggs, the last Pokémon, and Done without a trade.

Not tested:
- mGBA with its RTC turned off. The code then takes the battle path by itself, the same path the explicit option uses.
- An older save from the release ROM. The flags it uses are the old ones and the new vars start at 0.

## Pass 18: Alola identity in the Sevii Islands (8 Dec 2026)

Correction from the user: the Sevii events happen after Red/FireRed and the Ruby is not obtainable. The One Island Wonder Pokéfan therefore unlocks its larger table once Seven Island has been visited (`FLAG_WORLD_MAP_SEVEN_ISLAND`), not with `FLAG_GOT_RUBY` (commit 02d043d749).

### Arrival story (One Island harbor)
- Where: `data/maps/OneIsland_Harbor_Frlg/scripts.inc`, the dock sailor (`LOCALID_ONE_ISLAND_HARBOR_SAILOR`).
- First landing: an OnFrame script plays it once (`VAR_SE_SEVII_ALOLA_STORY` 0 → 1). Alola ships stopped here for generations, their Pokémon stayed, all wild fauna is now Alolan, and even a traveller's Pikachu becomes Alolan Raichu here.
- Talking to him later: the short "It's not just PIKACHU…" text (Exeggcute, Cubone), then the usual sail menu.
- Older saves that had already reached One Island (`FLAG_WORLD_MAP_ONE_ISLAND` set): no scene, the var becomes 2, and the full story plays the first time the player talks to him.

### Wild tables
- `tools/sfr/se/sevii_alola_wild.py` rewrites the species of 50 FireRed Sevii tables (grass, cave, Surf, all three rods) and keeps every level. Only the `_FireRed` labels are compiled; the LeafGreen copies are unused.
- Unchanged: Tanoby chambers, Altering Cave, and all fixed/gift/legendary/story encounters.
- Sea and fishing come in three groups: islands 1-3, 4-5, 6-7. Pond tables (Cape Brink, Five Isle Meadow area) and cave water use their own lists.

| Island | Area | Biome | Levels | Species (rare in brackets) |
| --- | --- | --- | --- | --- |
| One | Kindle Road | volcanic coast | 60-64, water 50-62 | Yungoos, Salandit, Pikipek, Geodude-A, Mudbray, Oricorio Baile (Turtonator, Salazzle) |
| One | Treasure Beach | beach | 60-64 | Sandygast, Crabrawler, Exeggcute (Exeggutor-A, Palossand, Drampa) |
| One | Mt. Ember | volcano | ~57-69 | Salandit, Geodude-A, Graveler-A, Turtonator, Crabominable |
| Two | Cape Brink | flowers, pond | 60-64 | Cutiefly, Oricorio Pom-Pom, Bounsweet, Petilil, Comfey (Tsareena, Lilligant) |
| Three | Port | town | 48-64 | Rattata-A (Pikachu) |
| Three | Bond Bridge | sea bridge | 60-64 | Pikachu, Togedemaru, Grubbin, Passimian |
| Three | Berry Forest | jungle | 60-64 | Exeggcute, Oranguru, Passimian (Exeggutor-A, Tsareena) |
| Four | Icefall Cave | ice cave | 60-74 | Vulpix-A, Sandshrew-A, Snorunt, Sneasel, Vanillite (Ninetales-A, Absol, Crabominable) |
| Five | Meadow | grassland | 62-66 | Rockruff, Stufful, Lillipup, Oricorio Pa'u (Bewear, Lycanroc) |
| Five | Memorial Pillar | | 48-54 | Comfey, Cottonee |
| Five | Lost Cave | ghost cave | 53-74 | Sandygast, Gastly, Drifloon (Mimikyu) |
| Six | Water Path | marsh | 62-66 | Grimer-A, Goomy (Muk-A, Sliggoo) |
| Six | Ruin Valley | ruins | 60-64 | Cubone, Diglett-A, Oricorio Sensu (Marowak-A, Drampa, Mimikyu) |
| Six | Pattern Bush | bug forest | 58-62 | Grubbin, Charjabug (Pinsir, Vikavolt) |
| Seven | Sevault Canyon | canyon | 62-68 | Rockruff, Jangmo-o, Cubone, Marowak-A (Hakamo-o, Lycanroc, Kommo-o, Golem-A) |

Dialogue that named species no longer wild:
- Water Path house size measurer: Heracross → Pinsir. `src/pokemon_size_record.c` keeps the same var, so the saved record carries over.
- Pattern Bush trainer line: changed to Pinsir.

### Evolutions
- `GetEvolutionRegion()` (include/regions.h) returns Alola whenever the player is in a Sevii mapsec. That covers the harbor, interiors, Navel Rock and Birth Island; Vermilion harbor counts as Kanto. The table's `IF_REGION` / `IF_NOT_REGION` checks use it.
- In Sevii:
  - Pikachu + Thunder Stone → Alolan Raichu.
  - Exeggcute + Leaf Stone → Alolan Exeggutor.
  - Cubone at Lv28+ **at night** → Alolan Marowak. By day it does not evolve in Sevii, as in the base table.
- Outside Sevii the old rules stay. Alolan forms keep their own evolutions anywhere.
- What counts is where the evolution triggers, not where the Pokémon was caught.
- Pokédex: the branch reads "in the Sevii Islands" / "outside the Sevii Islands".

### Tests
Played (mGBA, prepared starts):
- First Seagallop arrival from Vermilion: story at the dock, then sailing both ways.
- Second talk: short text, then the menu.
- World flag set without the var: no scene; talking gives the full story.
- Hoenn-OT Pikachu + Thunder Stone inside the One Island PC → Alolan Raichu.
- Cubone with Rare Candy in Sevii: no evolution by day at Lv28/29; at night at Lv30 → Alolan Marowak.
- Grass on Kindle Road: Oricorio Baile, Geodude-A 62, Graveler-A 64.
- Icefall Cave: Vulpix-A 61, Snorunt 60/64.
- Sevault Canyon: Graveler-A 64, Golem-A 67.
- Fixed encounter at the Mt. Ember summit: the Blacephalon battle (Lv75) still starts.

Source checks:
- `test/se_sevii_alola.c`:
  - Pikachu in Sevii vs Kanto and Hoenn;
  - Exeggcute;
  - Alolan forms and normal Vulpix;
  - Cubone outside Sevii and by day in Sevii;
  - Kindle Road water, fishing and land tables.
- `make check TESTS="SE"` 47/47.
- `make check-se` 0 problems.
- `npc_audit.py` 0 / 26 doubtful.

Not tested in the emulator:
- Surf and fishing: the GUI automation kept missing the bite. These are covered by the table unit test only.
- Exeggcute's and Vulpix-A's evolutions (covered by the unit test).
- A real save made with the release ROM before this patch.

## Pass 19: Wallace at the Sootopolis Gym door, HMs only in Hoenn (8 Dec 2026)

### Wallace blocking the Gym door (tester report, screenshot)
- Report: after Rayquaza, Wallace says "I shall be waiting for you in the gym." but stands in front of the door, so the player cannot enter.
- That line is the branch for a player who already has HM07. In this state Wallace stands at (31,33), right in front of the door (31,32), and only `GiveWaterfall` hid him. A save that has Waterfall with Wallace still outside (any route to the item other than his gift) had no way past him.
- Fix (`data/maps/SootopolisCity/scripts.inc`):
  - Wallace's talk script checks `FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE` first (Maxie and Archie must have left). Then: Waterfall already in the Bag → his line, `FLAG_RECEIVED_HM_WATERFALL` set, and he goes into the Gym (same fade as after the gift); otherwise the gift.
  - OnTransition: with `FLAG_RECEIVED_HM_WATERFALL` set, `FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE` is set, so Wallace is never at the door after the gift.
- mGBA (prepared save, state 5, Maxie/Archie flag set by hand): the scene looks like the tester's screenshot. Talking to Wallace gave Waterfall and he left the door; flags 0x138 and 0x330 set. Not played: the branch for a save that already had Waterfall. Entering the door after a real map reload was not checked (the test save kept the door closed because the flag was set in RAM without reloading the map).

### HMs only in Hoenn
Checked against the HM lists for FireRed/LeafGreen, HeartGold/SoulSilver and Diamond/Pearl/Platinum, and a search of every `ITEM_HM` in the maps.

| Place | Was | Now |
| --- | --- | --- |
| Celestic Town ruins, elder (Sinnoh) | HM Surf | no gift; her post-gift lines |
| Iron Island, Riley (Sinnoh) | HM Strength | no gift; he says he trains inside and leaves |
| Oreburgh Gate hiker (Sinnoh) | HM Rock Smash | no gift; explains that Hoenn badges allow Rock Smash |
| Route 217 item ball (Sinnoh) | HM08 (Dive in this game) | PP Up |
| Solaceon Ruins room 7 ball (Sinnoh) | HM05 (Flash) | Max Revive |
| Ice Path 1F ball (Johto) | HM Waterfall | Never-Melt Ice |
| Route 16 house, girl (Kanto) | HM02 Fly | Sharp Beak |
| Safari Zone Secret House (Kanto) | HM03 Surf | Ability Capsule |
| Fuchsia warden, Gold Teeth (Kanto) | HM04 Strength | Big Nugget |
| Route 2 Oak's aide (Kanto) | HM05 Flash | Everstone |
| S.S. Anne captain (Kanto) | HM01 Cut | unchanged: the ship has left in this game (`VAR_MAP_SCENE_VERMILION_CITY` 3), unreachable |

Already without HMs: Ember Spa (Rock Smash), Icefall Cave, Ilex Forest, Cianwood, Ecruteak, Route 42, Rocket HQ, Route 36, Pallet Town, Eterna, Veilstone, Lost Tower, Great Marsh, Sunyshore. Saves that already got one of these HMs keep it.

Source checks: `make check-se` 0 problems, `npc_audit.py` 0 / 26, no new text over 208 px.

## Pass 20: DexNav registration can be cleared (9 Dec 2026)
- Tester report: after registering a species with R in the DexNav there was no way to unregister it; the header kept "Search Tentacruel" in areas where it does not live.
- Fix (`src/dexnav.c`): in the DexNav, R on the registered species or on an empty slot (X) clears the registration; the header goes back to "R REG. SELECT ITEMS".
- mGBA (played): registered Tentacool (var set by hand) in Sootopolis, which has no Tentacool; R on an empty land slot → var 0x404E = 0, header reset. Not played: registering then clearing on the same species (the code path for registering is unchanged).
- Detector mode (question from PokéCommunity): it is always on once the DexNav is obtained (Devon Corp 3F; older saves get it on load). Hidden Pokémon only appear on the 33 Hoenn maps with a hidden table (routes 101-134 with tables, Petalburg Woods, Granite Cave, Fiery Path, Jagged Pass, Meteor Falls, Mt. Pyre, Shoal Cave, Safari Zone South).

## Pass 21: empty nickname, DexNav creeping with Auto Run, detector rate (9 Dec 2026)
- Empty nickname: deleting the whole name and pressing OK left the Pokémon with a blank name. Upstream (#10942) changed `SaveInputText` to always copy the entry. Restored the vanilla check in `src/naming_screen.c`: an empty or all-space entry keeps the previous name (also for caught Pokémon, eggs, the player and boxes).
- DexNav (Maxl8): the Pokémon fled as soon as the player got close. Creeping is holding A while moving, but with Auto Run on, the run branch in `src/field_player_avatar.c` came first, so the player ran even with A held and the Pokémon fled ("moved too fast"). Creeping (DexNav search + A held) is now checked before running.
- Detector rate (Toonposter): hidden Pokémon are checked every 50 steps with a 40% chance (upstream 100 steps, 25%): about 125 steps on average instead of 400.
- Source checks: build without warnings, `make check TESTS="SE"` 47/47, `make check-se` 0 problems. Not played in mGBA: the three changes.

## Pass 22: Hisuian forms in Sinnoh (9 Dec 2026)
Request: Hisuian forms and their evolutions live in Sinnoh as natives, in the places Legends: Arceus has them; fitting trainers use them; Pokémon that evolve in Sinnoh take the Hisuian branch.

### Evolutions
- `GetEvolutionRegion()` (include/regions.h) returns `REGION_HISUI` in Sinnoh, so the table's "in Hisui" conditions apply there:
  - Petilil + Sun Stone → Hisuian Lilligant;
  - Quilava 36 → Hisuian Typhlosion; Dewott 36 → Hisuian Samurott; Dartrix 36 → Hisuian Decidueye;
  - Rufflet 54 → Hisuian Braviary; Goomy 40 → Hisuian Sliggoo; Bergmite 37 → Hisuian Avalugg.
- Outside Sinnoh the normal branch applies. Hisuian forms keep their own evolutions anywhere:
  - Growlithe-H + Fire Stone; Voltorb-H + Leaf Stone; Zorua-H 30;
  - Sneasel-H with Razor Claw by day → Sneasler; Qwilfish-H knowing Barb Barrage → Overqwil; Sliggoo-H in rain or fog → Goodra-H.
- New Legends: Arceus evolutions:
  - Stantler using Psyshield Bash 20 times → Wyrdeer;
  - Basculin White-Striped taking 294 recoil damage → Basculegion;
  - Scyther + Black Augurite → Kleavor;
  - Ursaring + Peat Block at night → Ursaluna.
  - Black Augurite and Peat Block: Celadon Dept. Store 4F; Razor Claw: Route 224, Victory Road, Galactic HQ.
- Stantler had no way to learn Psyshield Bash, so Wyrdeer was impossible. It now learns it at Lv 21, as in Legends: Arceus (`gen_9.h`).
- Pokédex: the Hisui condition reads "in Sinnoh" / "outside Sinnoh".

### Wild (`tools/sfr/se/sinnoh_hisui_wild.py`, from arrival in Sinnoh, normal and post-League tables)

| Legends: Arceus place | Sinnoh map | Species |
| --- | --- | --- |
| Obsidian Fieldlands | Route 202 (grass) | Stantler |
| Fieldlands lakes | Lake Verity (Super Rod) | Basculin White-Striped |
| Ramanas Island | Route 205 South (Good Rod) | Qwilfish-H |
| Tranquility Cove | Route 213 (Super Rod) | Qwilfish-H |
| Cobalt Coastlands | Route 222 (Super Rod) | Basculin White-Striped |
| Veilstone Cape | Route 214 (grass) | Growlithe-H |
| Sacred Plaza | Route 210 North (grass) | Voltorb-H |
| Celestica Trail | Route 211 East (grass) | Sneasel-H |
| Sonorous Path | Route 211 West (grass) | Teddiursa |
| Coronet Highlands | Mt. Coronet outside south (grass) | Rufflet |
| Rainy marsh | Route 212 North (grass) | Goomy |
| Cottonsedge Prairie | Route 212 South (grass) | Petilil |
| Bonechill Wastes | Route 217 (grass) | Zorua-H |
| Avalugg's Legacy | Route 217 (grass) | Avalugg-H |
| Alabaster Icelands | Route 216 (grass) | Bergmite |
| Lake Acuity | Acuity Lakefront (grass) | Braviary-H |

- Each species takes a 4-5% slot (Super Rod 15%, Good Rod 20%) whose species also has another slot in that table, at that slot's levels.
- The Iron Island Qwilfish is now the Hisuian one; normal Qwilfish stays in Johto and Kanto. Normal Sneasel stays on Route 216 and at Lake Acuity, as in Legends: Arceus's Icelands.
- Wonder Trade (Jubilife, after 4 Sinnoh badges): added Growlithe-H, Voltorb-H, Qwilfish-H, Sneasel-H, Zorua-H, Petilil, Rufflet, Goomy, Bergmite, Basculin White-Striped, Stantler.
- `sinnoh_wild_additions.py` was not re-run: it rebuilds the post-League tables from the normal ones and would undo later edits (it changed Route 228 and Trophy Garden in a trial run, which was reverted).

### Trainers (`tools/sfr/se/sinnoh_hisui_trainers.py`)
Gym Leaders and Elite Four, first battle: added before the ace, at the level of the second-strongest Pokémon. Rematch: replaces the weakest non-ace Pokémon, at its level.

| Trainer | Hisuian Pokémon | Rematch replaces |
| --- | --- | --- |
| Roark | Arcanine-H 74 | Probopass |
| Gardenia | Lilligant-H 74 | Jumpluff |
| Maylene | Sneasler 75 | Hitmontop |
| Wake | Basculegion 74 | Sharpedo |
| Fantina | Zoroark-H 74 | Banette |
| Byron | Goodra-H 74 | Skarmory |
| Candice | Avalugg-H 74 | Mamoswine |
| Volkner | Electrode-H 74 | Jolteon |
| Aaron | Kleavor 79 | Yanmega |
| Bertha | Ursaluna 80 | Whiscash |
| Flint | Typhlosion-H 82 | Greninja |
| Lucian | Braviary-H 83 | Mr. Mime |

Cynthia, Lucas and Team Galactic are unchanged.

Route trainers (37): one Hisuian Pokémon each, chosen by class. Added to teams of 1-2, or replacing the weakest non-last Pokémon in teams of 3+:
- Black Belt / Ninja Boy: Sneasler, Zoroark-H.
- Battle Girl, Aroma Lady, Lass: Lilligant-H.
- Fisherman: Overqwil, Basculegion.
- Skier: Avalugg-H, Zoroark-H.
- Hiker: Arcanine-H, Kleavor, Ursaluna.
- Bird Keeper: Braviary-H.
- Ruin Maniac: Electrode-H, Kleavor.
- Psychic: Wyrdeer, Braviary-H.
- Ranger: Ursaluna, Wyrdeer, Decidueye-H.
- Dragon Tamer: Goodra-H.
- Ace Trainer: Kleavor, Decidueye-H, Goodra-H.
- Veteran: Typhlosion-H, Samurott-H.

Arcanine and Electrode on Sinnoh teams are the Hisuian ones (keeping held items). Moves are written only where the team already lists moves, and every move was checked against the species' learnsets.

### Checks
- Source: build without warnings; `make check-se` 0 problems; `make check TESTS="SE"` 52/52. New `test/se_sinnoh_hisui.c` covers:
  - Sinnoh evolving as Hisui;
  - Petilil in Sinnoh and in Hoenn;
  - the level branches;
  - Hisuian forms evolving outside Sinnoh;
  - Psyshield Bash in Stantler's learnset.
- Not played in mGBA: wild encounters, trainer battles, evolutions in the field.

## Pass 23: TMs with no source sold in department stores (9 Dec 2026)
Request: the 27 TMs that had no source anywhere go to the department stores of Celadon, Goldenrod, Lilycove and Veilstone.

Found by the guide generator (`tools/sfr/se/gen_guide.py`): no item ball, gift, hidden item or mart had them. All are reusable and cost the price set in `src/data/items.h` (3000 for most).

| Store | Clerk | TMs added |
| --- | --- | --- |
| Celadon Dept. Store 2F (Kanto) | TM clerk (existing list) | TM58 Endure, TM64 Explosion, TM73 Thunder Wave, TM75 Swords Dance, TM77 Psych Up, TM82 Sleep Talk, TM90 Substitute |
| Goldenrod Dept. Store 5F (Johto) | clerk who only greeted before; now a TM shop | TM52 Focus Blast, TM54 False Swipe, TM56 Fling, TM60 Drain Punch, TM61 Will-O-Wisp, TM65 Shadow Claw, TM66 Payback |
| Lilycove Dept. Store 4F (Hoenn) | left (attack) and right (defense) clerks | left: TM55 Brine, TM57 Charge Beam, TM68 Giga Impact, TM86 Grass Knot; right: TM51 Roost, TM67 Recycle |
| Veilstone Dept. Store 3F (Sinnoh) | two clerks that used the generic Sinnoh mart | right: TM72 Avalanche, TM74 Gyro Ball, TM76 Stealth Rock, TM91 Flash Cannon; left: TM78 Captivate, TM83 Natural Gift, TM88 Pluck |

Also: the two redundant `waitstate` after `special ChoosePartyMon` in `data/scripts/se_wonder_trade.inc` are removed. The macro already ignored them (build warning), so the ROM is byte-identical for that part.

Status: source and build checked (CRC32 F862F2CB, `make check-se` 0 problems, 52/52 SE tests). Prepared: not yet played in the emulator.

## Pass 24: GitHub issues #4 and #5, Feebas, nature and gender Psychic (9 Dec 2026)

### Issue #5: no experience when a Pokémon faints from poison (ModernSilver)
- Cause (pokeemerald-expansion): `DoEndTurnEffects` skips to the trainer slides as soon as `gBattleOutcome` is set. Residual damage (poison, Toxic, burn, Leech Seed...) runs `checkteamslost`, which sets `B_OUTCOME_WON` when the last wild Pokémon faints, so `ENDTURN_FAINTED_MON_ACTIONS` (the experience step) never ran.
- Fix (`src/battle_end_turn.c`): with a decided outcome, the end of turn jumps to `ENDTURN_FAINTED_MON_ACTIONS` first (resetting the per-battler counters, otherwise the loop stepped past it), then to the slides.
- Tests: `test/se_exp_status.c` (poison, Toxic, burn, Leech Seed in wild battles). The test runner plays trainer battles as recorded battles, which never give experience, so trainer battles are not covered by an automated test; the code path is the same.
- Full suite: 5679 passed. Two failures not related: "Item descriptions fit" (Rydel's bike text, already failing) and "AI thinking time (doubles, no flags)" (also fails with the previous `battle_end_turn.c`).

### Issue #4: Steven invisible after Petalburg Gym (ModernSilver)
- Not invisible: after Norman, Wally's dad takes the player into his house for HM03; the Mega Ring scene starts when the player walks out of Wally's house (7,6), but Steven always walked to the Gym door (15,10), off screen.
- Fix (`data/maps/PetalburgCity/scripts.inc`): at Wally's door Steven starts at (7,10) and walks up to (7,7); at any other place, the old Gym-door scene. Path checked walkable in the layout.
- Steven now also says that a few stones fell on Route 114 and that the starter's stone may be there (Sceptilite, Blazikenite and Swampertite are there).
- Prepared: test ROM warping a real save (f9nut's, Route 102) to Wally's door with `VAR_SE_MEGA_RING_STATE` 1: Steven walks up visible and the dialogue starts.

### Feebas (question)
- Route 119: 1% with the Super Rod anywhere, plus Emerald's six Feebas tiles (50%, any rod). Source.

### Nature and gender Psychic (zztung11's suggestion; one NPC, outside Hoenn)
- Goldenrod Pokémon Center (10,3), Psychic (`OBJ_EVENT_GFX_PSYCHIC_M_HNS`). Free. Choose a party Pokémon, then Nature (list of the 25 with their effects, like a mint: hidden nature, stats recalculated) or Gender.
- Gender: `SE_SetBoxMonPersonality` (`src/pokemon.c`) changes the low byte of the personality and moves the four substructures to their new order; shininess and the hidden nature are set again; the checksum is a sum and stays valid. Species with one gender or none are refused; Eggs are refused.
- Tests: `test/se_trait_changer.c`. Prepared: nature change played in the test ROM (list, message, new nature).

### Feebas on Route 119 (ModernSilver's request)
- Like Omega Ruby and Alpha Sapphire: on Route 119, any rod has a 5% chance of a Feebas (Lv 20–25) anywhere (`SE_IsRoute119FeebasBite`, `src/wild_encounter.c`). Emerald's six Feebas tiles (50%) and the 1% in the Super Rod table stay.
- Test: `test/se_feebas.c`.

## Pass 25: pokeemerald-expansion 1.18.0 (9 Dec 2026)

Merged tag `expansion/1.18.0` (d3a8882). The repository already had upstream up to 10 Nov 2026 (83dc0468d6, Mining minigame); 71 commits were new.

### Conflicts (4)
| File | Resolution |
| --- | --- |
| `src/battle_script_commands.c` (Master Ball vs Ultra Beasts) | 1.18.0's fix, which is the same as ours (`ballId != BALL_MASTER`). |
| `src/tv.c` (`DoTVShow`) | Kept the Super Emerald guard (skip a show that is out of range or inactive, never loop); 1.18.0 uses an `assertf` there, which shows a blue screen in our builds. |
| `data/scripts/tv.inc` | 1.18.0's script: the slot stays in `VAR_0x8004` (same fix as ours); `GetSelectedTVShow` no longer exists. |
| `src/frontier_util.c` (`GetFrontierTrainerName`) | Kept the PWT names (`SE_PwtCopyTrainerName`); the partner branch moved elsewhere in 1.18.0 ("partner cleanup"). |

### Saves
- No change to `SaveBlock1`/`SaveBlock2` in the 71 commits (`include/global*.h` untouched; the Safari rework was already merged).
- Played: a Hoenn save (Route 102), a Sinnoh save (Valor Lakefront) and a Johto save (Goldenrod Pokémon Center) load, walk and open the menu.

### Tests
- Full suite: 5717 passed of 6138, 60/60 Super Emerald tests. Only failure: "Item descriptions fit" (Rydel's bike text, already failing). "AI thinking time (doubles, no flags)" passes again (1.18.0 speeds up the AI).

### Played in mGBA (test ROMs with a warp or a battle started from a map script)
- Double battle (Twins Gina & Mia) with status moves: Will-O-Wisp burn, burn damage, Growth, Absorb, sleep from disobedience (Lv 30, no badges: `B_OBEDIENCE_MECHANICS` unchanged).
- PWT: a paused challenge resumes; save, walk to the room, opponent card, "Ready to start", arena intro, 6-against-6 battle against Lorelei, a faint and the party menu.
- Hoenn Safari Zone: without a Pokéblock Case the attendant refuses (Emerald behaviour); with one, the player pays and enters the Safari Zone. Not reached: a Safari encounter.
- TV with no show on the air: "Dad might like this program", then the TV closes. Not reached: a show on the air.
- Note: an NPC added to a map is missing when a save made inside that same map is loaded (objects come from the save); it appears after leaving and entering again. Goldenrod Pokémon Center's Psychic is in the map file.
- Test ROMs are not committed. A battle started from a map script with `LOCALID_NONE` shows an `applymovement` error screen (press START to continue); real trainers start from their own object and do not.

## Pass 26: Pokémon Mansion Hotel, Lorelei's Sevii teams, no assert screens (10 Dec 2026)

### Pokémon Mansion Hotel (Cinnabar Island)
The user redrew the four floors (commit cf7e1558d1: layouts, `building_frlg` and `pokemon_mansion_frlg` tilesets, warps). The story: Agatha left the Elite Four, came to Cinnabar after the eruption, met the mansion's old owner and turned the ruin into the Pokémon Mansion Hotel, the start of the island's rebuilding.
- Region map name: "Mansion Hotel" (16-character limit). Dialogue says "Pokémon Mansion Hotel".
- Removed the old secret-switch `OnLoad` scripts on all floors: with `FLAG_POKEMON_MANSION_SWITCH_STATE` set in an old save they would have drawn the old gates over the new layout. `data/scripts/pokemon_mansion.inc` stays (no map calls it); its texts stay in the 2F script.
- Removed the seven Burglar/Scientist trainers and all wild Pokémon (8 tables). Every species of those tables is found elsewhere (checked).
- Kept the item balls and hidden items. Statues and diaries are now a plaque, a vase, a guest book, a postcard, a portrait, crates and a staff roster.
- Ground floor: bellhop, 12 guests from Kalos, Alola, Galar, Johto, Sinnoh, Paldea, Unova and Cinnabar, a waiter and a waitress in the dining room, and a maid.
- First floor: 6 guests in the bedrooms, 2 maids and the terrace guests (below).
- Top floor: the great hall with the book "The Rebirth of the Mansion" (3 pages), readers, a painter, the mansion's old owner, a maid, and Agatha's room.
- Basement: cook, chef and a second cook in the kitchen, a porter in the storeroom, a maid in the laundry, a waiter and a waitress on break, and a cook who talks about the macarons that vanish from the back storeroom (Victini, `SE_EventScript_Leg_VICTINI`, unchanged).
- Agatha (`TRAINER_AGATHA_HOTEL`, Lv 71-74): Spiritomb, Banette, Marowak-Alola, Chandelure, Mimikyu, Gengar. Five of six differ from her PWT team (Gengar is her signature). After the battle she mentions the little guest in the cellar.
- Terrace guests (user's request): 24 trainers, 3 per region (Johto, Hoenn, Sinnoh, Unova, Kalos, Alola, Galar, Paldea), Lv 59-61, 3-4 Pokémon each. Each day `SE_HotelSelectGuests` (`src/se_hotel.c`) draws five regions with the daily seed and one guest of each; the five terrace objects use `OBJ_EVENT_GFX_VAR_0-4`. Each one battles once a day (`FLAG_DAILY_SE_HOTEL_GUEST_0-4`, 0x3254-0x3258, cleared in `DoDailyEvents`). They are talked to, not sight trainers (their trainer changes each day).
- New Kanto trainer IDs 1488-1513 (FRLG numbering 624-649); `TRAINERS_COUNT_FRLG` 650 of 768, so no new save space.
- Staff sprites: `SINNOH_WAITER`, `SINNOH_WAITRESS`, `SINNOH_MAID`, `COOK`, `COOK_HNS`, `CHEF`, `SINNOH_WORKER`.

### Lorelei
- PWT (`tools/sfr/se/pwt_roster.py`, regenerated with `pwt_gen_data.py`, which now accepts an optional ability field): Alolan Ninetales (Snow Warning, Aurora Veil) and Alolan Sandslash (Slush Rush) replace Dewgong and Slowbro; Cloyster, Jynx, Lapras and Walrein stay.
- Four Island house: after the Rocket quest (`VAR_SE_ROCKET_QUEST` >= 7) she offers a battle once (`TRAINER_LORELEI_HOUSE`, Lv 74-78): Ninetales-Alola, Sandslash-Alola, Crabominable, Dewgong, Slowbro, Lapras. Three of six are not in her PWT team.

### No assert screens
- `include/assertf.h`: unless `SE_ASSERT_SCREENS` is 1, a resumable `assertf`/`errorf` takes its recovery path silently, as in a release build, and the debug menu stays. Fatal errors still stop. Tests unchanged.

### Checks
- Played (mGBA, Johto save in Goldenrod with test ROMs that warp): tour of the four floors (NPCs and colours correct), a terrace guest (Carmen of Unova, that day) talks and battles, Agatha's story, question and battle with the boss transition. A missing-object `applymovement` (the old blue screen) now goes on without a screen.
- Prepared: Lorelei's Four Island battle (same script pattern as Agatha's; needs the Rocket quest done).
- Source: teams checked from the `.party` files (the test build has no game trainer data). Tests: `test/se_mansion_hotel.c` (five regions per day, guests change over 30 days, once a day, no wild Pokémon); 64/64 SE tests.

### Old mansion references (follow-up, 10 Dec 2026)
- Source: searched every Kanto/Sevii map script, `data/text` and `src` for the old mansion ("burned-out", "abandoned", "Pokémon Mansion"). Three texts still described the ruin and now mention the hotel: the Cinnabar Island NPC (`CinnabarIsland_Text_ScientistsExperimentInMansion`), the trainer in the Cinnabar Pokémon Center (`..._Text_CinnabarGymLocked`) and Swimmer Missy on Route 20 (`Route20_Text_MissyPostBattle`). All lines fit 208 px.
- No other references: the Lab, Mr. Fuji, the Fame Checker and the Sevii islands don't mention the mansion; "Celadon Mansion" is a different building.
- Played: not yet (text only).

## Pass 27: Kukui's expedition in Sevii, Z-Moves, Tapus and Ultra Beasts (10 Dec 2026)
User's request (block "Sete" of three). New characters drawn by the user: Kukui, Burnet, Hau, Mallow, Lana, Olivia, Mina, Gladion, Lusamine (plus Hop, Leon and Magnolia for the next blocks).

### Graphics
- `tools/sfr/se/convert_alola_gfx.py` converts the user's RPG Maker sheets (4x4 frames of 32x48, drawn at 2x; checked: 2x2 blocks match except a few detail pixels) into 9 frames of 16x32 with one 16-colour palette each (`graphics/object_events/pics/people/se/`, `palettes/se/`), and the 80x80 large sprites (Leon's 160x160 is 2x) into 64x64 trainer pics with 16 colours (`graphics/trainers/front_pics/se/`). The user chose to reduce them to 64x64. Magnolia has no large sprite (she doesn't battle).
- 12 overworlds `OBJ_EVENT_GFX_SE_*` (appended before `NUM_OBJ_EVENT_GFX`, palette tags 0x1277-0x1282) and 11 trainer pics `TRAINER_PIC_SE_*`. New trainer classes: Captain, Kahuna, President.
- Speaker names go in the namebox: every line starts with the coloured `Name:` prefix that `SE_MoveSpeakerNamesToNamebox` moves into the box. Agatha's hotel lines (pass 26) used a plain prefix and now use the namebox too.

### Save data
- Flags 0x2600-0x2646 (`include/constants/flags_se_sevii.h`, free part of the Johto extended block, never set by older saves); vars `VAR_SE_ZQ_STATE` 0x5062 and `VAR_SE_ZQ_KUKUI_CRYSTAL` 0x5063 (extended vars). 9 new Kanto trainers 1514-1522 (FRLG numbering 650-658, `TRAINERS_COUNT_FRLG` 659 of 768): no new save space.
- `B_FLAG_NO_WHITEOUT` = `FLAG_SE_NO_WHITEOUT` (0x2630), set only around Hau's practice and Kukui and Burnet's double battle; the party is healed after both.

### The story
- One Island: when the player is on the island and hasn't met the expedition (`VAR_SE_ZQ_STATE` 0, not during Bill's first-arrival scene), Hau calls out by the harbor: YES, he leads the player into House2; NO, he runs ahead. The old man by the harbor points at the house until the introduction. The introduction runs on entering House2 whatever the state (direct entry, a save from before this update, or after Hau): Burnet explains how Alolan forms settled in Sevii (ships from Alola, as the harbor sailor says), Kukui explains Z-Moves (crystal held, move of the same type, Z-Power Ring, once per battle, START in the move menu), gives the Z-Power Ring and the first crystal, and Burnet presents the four trials. A full Bag keeps the gift pending with Kukui.
- Kukui's first crystal is one of the three One Island crystals: Firium Z or Rockium Z if the party has damaging moves of that type (the most moves wins), Normalium Z otherwise. `VAR_SE_ZQ_KUKUI_CRYSTAL` records it; Mt. Ember's item ball and Olivia's reward give the two others (`SE_ZQ_PickPrimaCrystal`/`MarkPrimaCrystal`), in any order.
- Hau waits by House2's door: he checks that a party Pokémon holds a type Z-Crystal and knows a damaging move of its type (explains how to GIVE it, or which type is missing), then battles with his own Z-Move (Raichu-Alola @ Electrium Z). Can be put off, repeated after a loss (no white-out) and after a win.
- House2: the lass who lived there now stands outside. Kukui keeps the Alolan starters as an option of his menu (`SE_EventScript_Starters_ALOLA` unchanged: three Pokémon, room check, `FLAG_SE_GIFT_STARTERS_ALOLA`, so a save that already got them keeps them). The wall map and Burnet list the trials left; after the report they show the guardians and anomalies; Burnet's notes on the table add hints.
- Each trial: a question about the place (Berry, Pokémon, move or painting; a wrong answer can be retried), then a battle (Lv 60-63, the captain's Z-Move on the last Pokémon). The crystal is given after the win; with a full Bag it waits for the next talk. Any order.
- Report: Burnet, with the four trials done, sets `FLAG_SE_ZQ_REPORTED` (`VAR_SE_ZQ_STATE` 3): the Tapus and the Ultra Beasts appear, Lusamine moves to Cape Brink, and Kukui offers the double battle. Lusamine, Gladion and the double battle are not needed for the report.
- Kukui and Burnet (`trainerbattle_two_trainers_sn`, no white-out): Kukui attacks with Lycanroc @ Rockium Z, Incineroar (Fake Out, Intimidate) and Braviary (Tailwind); Burnet supports with Musharna (Trick Room, Helping Hand, Reflect), Comfey (Floral Healing, Helping Hand) and Alolan Ninetales (Aurora Veil). Repeatable; the first win gives a Gold Bottle Cap.
- Lusamine: Two Island, by the market, until the report; then Cape Brink, beside the anomaly where Nihilego now rests, with hints about the other Ultra Beasts and an optional battle (Lv 67-69, Milotic @ Psychium Z); first win: Psychium Z.
- Gladion: Five Island once Team Rocket's case is closed (`VAR_SE_ROCKET_QUEST` 7); talks about the expedition and Lusamine; optional battle (Lv 64-66, Silvally @ Darkinium Z); first win: Darkinium Z.

### The 18 type Z-Crystals
| Island | Crystal | Where |
|---|---|---|
| One | Normalium / Firium / Rockium | Kukui's gift (suits the party), Mt. Ember exterior item ball (45,27), Olivia's trial (Mt. Ember, 24,32) |
| Two | Electrium Z | Cape Brink item ball (6,13) |
| Two | Psychium Z | Lusamine's first win (Cape Brink, after the report) |
| Three | Grassium Z | Mallow's trial (Berry Forest, 41,36) |
| Three | Buginium Z | Berry Forest item ball (29,19) |
| Three | Poisonium Z | Bond Bridge item ball (58,10) |
| Four | Waterium Z | Lana's trial (by Icefall Cave, 37,13) |
| Four | Icium Z | Icefall Cave, back room item ball (9,14) |
| Four | Dragonium Z | Four Island item ball (19,15) |
| Five | Darkinium Z | Gladion's first win (Five Island, after the Rocket quest) |
| Five | Ghostium Z | Lost Cave, room 4 item ball (5,5) |
| Six | Groundium Z | Ruin Valley item ball (35,31) |
| Six | Steelium Z | Pattern Bush item ball (20,15) |
| Seven | Fairium Z | Mina's trial (Seven Island, 17,10) |
| Seven | Flyinium Z | Sevault Canyon item ball (10,50) |
| Seven | Fightinium Z | Seven Island karate fan (12,10): show a Pokémon that knows a Fighting move |
No species crystals were added (their moves and animations were not checked).

### Tapus and Ultra Beasts
- Before: all 4 Tapus and the Ultra Beasts were static encounters from `se_dexfill`, shown after the Sinnoh League (`IsObjectTemplateHidden`). Tapu Koko and Tapu Lele were both at Cape Brink.
- Now they also need Burnet's report (`SE_ZQ_IsGatedLegend`). A caught one stays caught (its flag hides it everywhere), so older saves keep their captures; those not caught yet wait for the report.
- Moved: Tapu Koko Cape Brink → Kindle Road (13,51); Tapu Lele Cape Brink → Memorial Pillar (11,45); Nihilego Treasure Beach → Cape Brink (9,35), Lusamine's anomaly. Unchanged: Tapu Bulu (Berry Forest), Tapu Fini (Treasure Beach), Kartana (Berry Forest), Buzzwole and Pheromosa (Pattern Bush), Xurkitree and Celesteela (Water Path), Guzzlord and Stakataka (Sevault Canyon), Naganadel (Sevault Canyon entrance), Poipole (Treasure Beach), Blacephalon (Mt. Ember summit). Cosmog and Necrozma (Ruin Valley) are not part of the gate.
- Retries: fleeing or knocking one out leaves the object in place (the flag is only set on a catch), so it is there again on re-entering the map; after a catch the object is removed and its flag saved, so it can't come back after saving, loading or changing maps.

### Checks
- Played (mGBA, new save with a test ROM that sets flags and warps; Lv 90 test party): Hau by the harbor, YES (led into the house) and NO (runs ahead, then direct entry with Hau inside); the full introduction (Z-Power Ring and Firium Z chosen for a party with two Fire moves); Hau's practice with Firium Z held: Garchomp used Inferno Overdrive, Hau's Raichu came next; Mallow's trial: wrong answer, right answer, battle start; Burnet's report; Kukui's menu (four options) and the double battle against Kukui and Burnet; the Mt. Ember ball gave Normalium Z when Firium was Kukui's; visibility tour before and after the report (Lusamine in town then at the cape, Nihilego and Tapu Koko only after, Tapu Lele at the Memorial Pillar, Gladion only with the Rocket quest done, the four captains).
- Prepared: Lana's, Olivia's and Mina's trials (same script as Mallow's), Lusamine's and Gladion's battles and rewards, the other item balls, full-Bag paths.
- Source: `test/se_zquest.c` (One Island crystals in every order, trial count, gate, object states).

## Pass 28: Dynamax in Sinnoh's Battle Park (10 Dec 2026)
User's request (block "Dinamax" of three). Characters: Magnolia (overworld only), Hop and Leon (pass 27 graphics).

### Engine
- `B_FLAG_DYNAMAX_BATTLE` = `FLAG_SE_DYNAMAX_BATTLE` (0x2500): the player can Dynamax only while it is set. Set around Hop's and Leon's battles and while the Battle Tower's Dynamax challenge is loaded; cleared after those battles, when the challenge data is swapped out (talking to the normal counters, leaving to the Battle Park) and on any white-out (`DoWhiteOut`).
- Opponents: party trainers Dynamax only with `Dynamax Level` in their `.party` entry (unchanged engine rule; Hop's Rillaboom and Leon's Charizard). Facility trainers (`battle_frontier.c`) may Dynamax while the flag is set (Dynamax challenge, PWT formats in the next pass); one per battle, as for the player.
- Gigantamax: `P_GIGANTAMAX_FORMS` stays FALSE (ROM space); `SE_GMAX_CHARIZARD` enables only Charizard's Gigantamax form (species entry, graphics, form tables). ROM 98.90%.
- Flags 0x2500-0x2512 (`include/constants/flags_se_galar.h`), vars 0x5064-0x5068 (Dynamax challenge records). Trainers `TRAINER_SE_HOP_BATTLE_PARK` 2703 and `TRAINER_SE_LEON_BATTLE_PARK` 2704 (`SE_SINNOH_TRAINERS_COUNT` 52 of 1024): no new save space.

### Story
- Fight Area, after the Sinnoh League: Magnolia calls the player near the Battle Park entrance (first visit after the League, or talking to her), explains Dynamax (bigger, more HP, Max Moves for three turns, back to normal when switched out, once per battle, only where the energy allows it), gives the Dynamax Band and walks into the Battle Park.
- Battle Park: Magnolia (explains again, mentions the Dynamax challenge) and Hop. Hop explains when to use it, Max Guard and switching, then the practice battle (both sides can Dynamax; his Rillaboom does). Can be put off and repeated after a loss (no white-out, party healed). After the first win Leon walks in.
- Leon's exhibition (Lv 92-95: Aegislash, Dragapult, Haxorus, Seismitoad, Mr. Rime, Gigantamax Charizard). Repeatable; first win: Ability Patch. His PWT teams (next pass) are different.

### Battle Tower Dynamax challenge
- The singles counter of Sinnoh's Battle Tower asks "Single Battles / Dynamax Challenge" once the player has the Dynamax Band (the records board too). The challenge runs the normal single-battle scripts; its streaks and records (Lv 50 and Open) live in `VAR_SE_DMAX_TOWER_DATA` and are swapped into the singles slot while `FLAG_SE_TOWER_DATA_DMAX` is set (`SE_UseDmaxTowerData`/`SE_UseNormalTowerSlot`, `frontier_util.c`). The doubles counter, the normal singles choice and the Battle Park (before the Sinnoh/Hoenn swap) swap them back. A challenge saved halfway keeps the flag in the save.

### Checks
- Played (mGBA, test ROM): Magnolia's scene and the Dynamax Band; Hop's intro and practice battle (the player Dynamaxed: "Time to Dynamax!", Max Quake / Max Flare, HP raised); a Gigantamax Charizard in the player's party: "Time to Gigantamax!", G-Max Wildfire with the Gigantamax sprite; Leon's offer and battle start (Aegislash); the tower counter's new menu and the Dynamax challenge's rules text, then the normal single-battle flow.
- Prepared: Leon's Gigantamax (same form as above, AI Dynamax via `Dynamax Level`), the challenge's battles and records.
- Source: `test/se_dynamax.c` (records swap round trip, objects in order). `make check TESTS="SE"`: 69/69. `make check-se`: 0 problems. ROM CRC32 1C555384.

## Pass 28b: Sevii and Dynamax fixes asked after review (10 Dec 2026)
- Trial captains (Mallow, Lana, Olivia, Mina) are always on their maps now. Before Kukui's introduction (`VAR_SE_ZQ_STATE` < 2: Hau refused or never met) each one explains the Sevii challenge and sends the player to Kukui's house on One Island; no question or battle until then (`SE_ZQ_EventScript_<Captain>NotYet`).
- Hau's greeting by the harbor: the player and Hau turn to face each other wherever the player came in from (`getdirectiontoface` + `turnobject`).
- First visit to House2: Kukui (3,5) and Burnet (4,5) stand together in the middle of the room, facing each other, until the player leaves (`setobjectxyperm` in the map's OnTransition while state < 2). From the next visit they stand at their desks as before.
- Magnolia is not Hop and Leon's grandmother: both are her assistants (Magnolia's, Hop's and Leon's lines).
- Played (mGBA, test ROM): Hau greeting from the side (both turned), House2 first visit with the professors together, Mallow before the introduction (the whole message). Source: `test/se_zquest.c` updated (captains always shown).

## Pass 29: PWT, Galar and Alola guests and the Standard / Tactical / Free formats (10 Dec 2026)
User's request (block "PWT" of three). The cup decides who you face, the format decides the gimmick rules.

### Roster (tools/sfr/se/pwt_roster.py, pwt_variants.py; generated src/data/battle_frontier/se_pwt.h)
- Leon (Champion, region Galar): CHAMPIONS CUP team Aegislash, Dragapult, Haxorus, Seismitoad, Rhyperior, Gigantamax Charizard; WORLD CUP team Mr. Rime, Inteleon, Duraludon, Galarian Weezing, Toxtricity, Gigantamax Charizard. The CHAMPIONS CUP now draws 7 of 9 champions.
- WORLD CUP guests (rank G): Hop (Galar), Hau (Aloraichium Z), Mallow (Grassium Z), Lana (Waterium Z), Olivia (Rockium Z), Mina (Fairium Z), Gladion (Lucarionite and Darkinium Z). Teams designed for Super Emerald (to review).
- 8 new trainers appended at the end of `SE_PWT_TRAINER_*` and `FACILITY_CLASS_SE_*` (same order; saved bracket ids unchanged). Regions `SE_PWT_ALOLA` 6 and `SE_PWT_GALAR` 7. `pwt_gen_data.py` gained a 7th field `GMAX` (Gigantamax factor). `check-se` now also checks that both enums follow the roster.
- 894 PWT sets in total. The chosen cup still picks the team list (`SE_FrontierTrainerList`), so a resumed tournament loads the same teams.

### Formats (VAR_SE_PWT_FORMAT 0x5069)
- Lobby: cup, then format (STANDARD / TACTICAL / FREE / Rules / Cancel), then a summary with the cup, the format, its rules and the key items the player still lacks (Mega Ring, Z-Power Ring, Dynamax Band), then YES/NO before the party is entered. NO goes back to the format menu.
- STANDARD = the rules so far (Mega Evolution and Z-Moves, no Dynamax). Old saves in the middle of a tournament read 0 = Standard.
- TACTICAL: one of Mega Evolution, Z-Move or Dynamax per trainer and battle. In doubles both Pokémon share it: the partner's pending choice already blocks the other (move menu and AI), and at activation the first one to go uses it up (`SE_PwtTacticalGimmickSpent`, `TryActivateGimmick`). Cancelling a choice clears it (engine), so the player can choose again.
- FREE: one Mega Evolution, one Z-Move and one Dynamax per trainer and battle, on different Pokémon (engine rule: one gimmick per Pokémon).
- Dynamax in TACTICAL and FREE: the player with the Dynamax Band (`CanDynamax` accepts `SE_PwtDynamaxAllowed`), the AI with its ace (the Gigantamax Pokémon if any, else its last one; `SE_PwtFillOpponentParty`). Same rules for both sides (`HasTrainerUsedGimmick`).
- The rules come from the map (PWT) and the var: nothing to clear after a battle, they hold after saving and resuming, and the per-battle counters reset with every battle.

### Checks
- Played (mGBA, test ROM): lobby flow WORLD CUP → format menu → STANDARD and TACTICAL summaries, missing key items listed, confirmation, party entered.
- Prepared: matches against the new guests; Leon's Gigantamax in the PWT.
- Source: `test/se_pwt_formats.c` (format var and map; Tactical blocks Dynamax after a Mega Evolution and Free allows it, for the player and for the opponent; Tactical doubles share one gimmick). `make check TESTS="SE"`: 73/73. `make check-se`: 0 problems. ROM 98.92%, CRC32 7128146E.

## Pass 30: Frontier Pass, BP exchange clerks and the Two Island specialties (10 Dec 2026)
- FRONTIER PASS: the first PWT receptionist (singles or doubles) or Sinnoh Battle Tower receptionist the player talks to issues it if the player has none (`SE_EventScript_CheckFrontierPass`), and explains that the PWT, the Battle Park and the Battle Frontier are run by the same group and share Battle Points. Saves with BP but no pass get it on the next talk.
- Battle Frontier reception: with a pass already, the greeter says so ("you've battled at the PWT in Johto or the Battle Park in Sinnoh") instead of issuing it; Scott's scene follows as before.
- New BP exchange clerks (`data/scripts/se_bpshop.inc`), items that had no source in the game (not key items):
  - PWT lobby (21,12): the six Power items 16 BP; Ability Shield, Clear Amulet, Covert Cloak, Loaded Dice, Punching Glove 32 BP; Safety Goggles, Protective Pads, Utility Umbrella, Room Service, Eject Pack, Terrain Extender, Adrenaline Orb, Binding Band 24 BP.
  - Sinnoh Battle Tower lobby (21,5): Exp. Candy S/M/L/XL 2/4/8/16 BP, Dynamax Candy 8, the six feathers 1, Pomeg/Qualot/Hondew Berry 2, Jaboca/Rowap/Enigma Berry 8.
- Two Island market: the regional specialties (Lava Cookie, Rage Candy Bar, Old Gateau, Casteliacone, Lumiose Galette, Shalour Sable, Big Malasada, Pewter Crunchies, Jubilife Muffin) in every stock level, from the first visit.
- Played (headless mGBA, test ROMs): PWT receptionist issues the pass and the shared-points text; Frontier greeter with a pass; PWT clerk (BP window, menu, purchase of a Clear Amulet 40 → 8 BP); Battle Tower clerk welcome; Two Island market list with the specialties. `make check-se`: 0 problems. ROM 98.93%, CRC32 47A8094B.

## Pass 31: STANDARD / TACTICAL / FREE in the Battle Towers and the Battle Dome; wall clock (10 Dec 2026)
- User's choices: formats in the Hoenn and Sinnoh Battle Towers and Hoenn's Battle Dome; one streak per format; the Sinnoh Dynamax Challenge becomes FREE; the clock is set again at the wall clock at home.
- Counters: singles and doubles counters of both towers and of the Dome ask for the rules (`SE_FMT_EventScript_ChooseFormat`: STANDARD, TACTICAL, FREE, RULES, CANCEL; summary with the missing key items; confirmation). Multi and link multi counters set STANDARD. The results boards ask which rules' records to show.
- Records: `gSaveBlock3Ptr->seFormats` (at the end of SaveBlock3; old saves read zeros) holds the TACTICAL and FREE streaks, records and active streaks of each tower region and of the Dome (also its attempted/won flags). `SE_SetTowerFormat` / `SE_SetDomeFormat` swap them with the save's frontier fields; changing tower region and entering the PWT put the facility back on STANDARD first. A paused challenge keeps its format (lobbies don't swap when nothing changes).
- Old Dynamax Challenge records (VAR_SE_DMAX_TOWER_DATA) move once into Sinnoh's FREE singles slot; FLAG_SE_DYNAMAX_BATTLE is cleared. The old specials still work (FREE / STANDARD).
- Rules in battle: `SE_InFormatFacility` (PWT map, or Battle Tower / Dome battle type, not link; before the battle, the facility) for Dynamax and the TACTICAL limit; the AI Dynamaxes its ace in TACTICAL and FREE in every facility (`SE_ApplyFormatDynamaxAce`).
- Wall clock (players' house 2F): after the first setting it asks "Would you like to set the time?"; the new time keeps the game's day (never before the last saved local time), for flash carts that lose the clock (Maggiorana, PokeCommunity).
- Played (headless mGBA, test ROMs): Sinnoh tower singles counter → rules menu, TACTICAL summary, missing key items; wall clock question and the clock screen. Source: `test/se_dynamax.c` (tower formats round trip, regions, migration of the Dynamax records, Dome). ROM 98.93%, CRC32 726A9548.

## Pass 32: TM/HM pocket and League ribbons (Raja's report, 10 Dec 2026)
- TM/HM pocket: it had 64 slots (SaveBlock1) but the game has more than 100 TMs and HMs, so a full pocket refused new TMs ("Obtained the TM53! … Too bad! The Bag is full", Route 226). The pocket now lives in SaveBlock3 with 120 slots (`seTMsHMs`); `SE_MoveTMHMPocket` moves an old save's 64 slots there once when the game continues (new games start there). SaveBlock3 is 1516 of 1624 bytes.
- League ribbons: besides Hoenn's Champion Ribbon, every Pokémon in the party gets a ribbon on entering the Hall of Fame of the Johto League (first Indigo Plateau Hall of Fame), the Kanto League (the rematch after the eight Kanto badges) and the Sinnoh League (`SE_GiveLeagueRibbon`). They use the unused gift ribbon slots Marine, Land and Sky; the PokéNav names them "JOHTO / KANTO / SINNOH LEAGUE CHAMPION RIBBON". Pokémon that were already in the Hall of Fame get them the next time they enter it.
- Played (headless mGBA): an old save continues and the bag's pockets open (TM pocket empty in that save). Source: `test/se_bag.c` (move of the pocket, once, pointers).
- Also: `SE_InFormatFacility` now also needs a Battle Tower / Dome map outside battle (VAR_FRONTIER_FACILITY is 0, the Tower, everywhere else); `ClearBag` also empties the new pocket.
- Prepared: the three League ribbons on entering each Hall of Fame (not played through).
- Source: `test/se_bag.c`; `test/bag.c` (every TM and HM fit). `make check TESTS="SE"`: 78/78. `make check-se`: 0 problems. ROM 98.94%, CRC32 479C9DBD.

## Pass 33: more tourists on Cinnabar Island (11 Dec 2026)
- Cinnabar is a tourist island because of the Pokémon Mansion Hotel, but only a few people were outside. Twelve new NPCs, all on walkable land (Bill and the Seagallop are disabled on this map): a sunbather (18,30), a fisherman (34,30) and a Tuber (27,29) on the beach; a camper on the west path (5,13); an old couple on the north path (24,3)/(25,3); a tourist from Hoenn (13,26) and a man on the street (21,26); a lass looking at the hotel (12,11); a youngster on the east path (41,12); on the east beach a woman enjoying the breeze (41,25) and a boy (39,29).
- Played (headless mGBA, test ROM): the street and the beach with the new people; the man's text. Text widths checked (208 px). `make check-se`: 0 problems. ROM CRC32 369EC9DF.

## Pass 34: bigger Items and Key Items pockets (11 Dec 2026)
- Key Items had 30 slots, but the game gives about 50 key items that are kept (tickets, rods, charms, Mega Ring, Z-Power Ring, Dynamax Band, wings, Poké Flute, VS Seeker…); a full pocket would say "The Bag is full" and block story events that check for space first. Items also had only 30 slots.
- Items now have 80 slots and Key Items 64 (`seItems`, `seKeyItems`, appended at the end of SaveBlock1: 15700 of 15872 bytes). `SE_MoveItemPockets` moves an old save's 30 + 30 slots there once when the game continues (`seItemPocketsMoved`; new games start there). `ClearBag` and Wally's tutorial bag use the new pockets.
- Link battles (`LoadPlayerBag` / `SavePlayerBag`) now also back up and restore the three moved pockets (Items, Key Items, TMs/HMs), so the encryption-key change after a link battle can't scramble their quantities.
- Played (headless mGBA): the user's old save continues; its Potion is in the Items pocket and every pocket opens. Source: `test/se_bag.c` (move once, pointers and capacities; 64 different key items fit). `make check TESTS="SE"`: 80/80. `make check-se`: 0 problems. ROM CRC32 79031617.

## Pass 35: STANDARD / TACTICAL / FREE belong to the challenge entered (11 Dec 2026)
- Problem: outside battle the rules came from VAR_SE_PWT_FORMAT, which the counters' menu (choice, preview, cancel) and the results boards also wrote, and inside a Tower / Dome / PWT map a format counted as active with no challenge entered. Looking at another format's records swapped that format's records in and left it as the "current" one.
- Now three things are kept apart:
  - Chosen: VAR_SE_PWT_FORMAT is only the menu's choice. The counters no longer load records.
  - Entered: `tower_init` / `dome_init` call `SE_CommitTowerChallengeFormat` / `SE_CommitDomeChallengeFormat` before anything reads the streaks or makes an opponent. They load the chosen format's records (Tower: its region; Hoenn's Dome; not the PWT, which has one set of records) and keep the format in the new VAR_SE_FMT_CHALLENGE (0x506A, format + 1). Tower Multi and Link Multi are always entered in STANDARD.
  - Looked at: the results boards ask which records, `SE_ViewTowerRecords` / `SE_ViewDomeRecords` load them for the window and `SE_EndView…` restore the format that was loaded before.
- `SE_ActiveFormat()` returns SE_PWT_FORMAT_NONE unless a challenge is in progress (`challengeStatus` SAVING or PAUSED, VAR_FRONTIER_FACILITY Tower or Dome) and the player is in its facility (PWT, Tower or Dome maps) or in one of its battles (Tower / Dome battle type, not link). Then it returns the entered format, so STANDARD active and "no challenge" are different. Winning, losing, retiring or quitting without saving (WON / LOST / cleared status) end it, even in the lobby. The rules for Dynamax, the TACTICAL limit and the AI's Dynamax ace all use it, for both sides.
- Resuming a paused challenge (lobby `ResumeChallenge` of the Towers, the Dome and the PWT) calls `SE_ResumeChallengeFormat`: the entered format's records are loaded again.
- Older saves: without VAR_SE_FMT_CHALLENGE the entered format is the records slot loaded (Tower / Dome; before this change the counter loaded it when choosing) or, in the PWT, VAR_SE_PWT_FORMAT.
- Played (headless mGBA, test ROMs with a probe reading `SE_ActiveFormat()` every overworld frame):
  - Hoenn Tower: lobby before entering NONE; TACTICAL previewed, then NO and CANCEL: NONE, records untouched; TACTICAL entered (party, save): TACTICAL in the lobby and the elevator; game reloaded without saving: "didn't save" → NONE with the player still in the lobby.
  - Hoenn Tower with a TACTICAL Lv. 50 singles streak of 5 (set by the test hook): FREE singles records on the board (FREE loaded, streak 0), closing it brings back TACTICAL with the streak of 5 and no active format; entering TACTICAL: TACTICAL active in the battle room, streak still 5.
- Source: `test/se_format_lifecycle.c` (10 tests: the four facilities × three formats before and after entering; retiring, winning, cancelling, pausing, leaving and resuming; FREE records and a TACTICAL streak; Multi in STANDARD; in battle the battle type decides; the first and later opponents' Dynamax ace; older saves), `test/se_pwt_formats.c` (battles: TACTICAL limit for player and AI, singles and doubles, FREE allows one of each). `make check TESTS="SE"`: 90/90. `make check-se`: 0 problems. ROM CRC32 67367740.

## Pass 36: a capital letter after a colon (11 Dec 2026)
- User's rule: after ":" the next word always starts with a capital letter. 44 places in the game's texts (scripts, Canalave Gym lifts, PWT and Battle Frontier rules, Wonder Trade, Z-quest, Pal Park…) and five in C strings (move relearner, save error, Latios/Latias orb description, a Pokédex entry). A word that starts with a placeholder ({STR_VAR_1}, {PLAYER}…) is left as it is. No changed line is wider than 208 px.
- `make check-se`: 0 problems. ROM CRC32 FC71AC0A.

## Pass 37: under Sinnoh's cycling bridges (Raja's report, Route 227, 11 Dec 2026)
- Problem (video): from the grass, the player stepped sideways onto the middle of a cycling bridge (multi-level rail tiles), so he was under it. From there he could go along the bridge, which looked like riding the rail, until he hit the raised ends. On the bike he couldn't turn sideways (the vertical rail rule) or get off ("You can't dismount your BIKE here"), so he was stuck. The same happened on both rails of Route 227.
- Under a bridge (`SE_IsPlayerUnderCyclingBridge`: player below elevation 4 on a multi-level tile):
  - The bridge can only be crossed, not followed along: `CheckAcroBikeCollision` blocks movement in the rail's direction.
  - The bike can face any direction (`CanBikeFaceDirOnMetatile`).
  - The bike can be put away (`ItemUseOutOfBattle_Bike`).
  - The Combined Bike can switch modes.
  - On top of the bridge, and on Hoenn's rails, nothing changes.
- Map check: on Routes 212 South, 227 and 228 no ground area becomes unreachable. Only the bridge tiles themselves can no longer be walked along from below.
- Played (headless mGBA, test ROMs, Route 227):
  - Acro Bike from the top of the west rail (22,17): rides down over the bridge to the lower plateau.
  - From the grass at (21,25), under the bridge, on foot and on the bike: up and down blocked, getting off the bike works, turning and leaving sideways works.
- `make check TESTS="SE"`: 90/90. `make check-se`: 0 problems. ROM CRC32 59FD0CFA.

## Pass 38: Sevii expedition encounters, Dynamax aces and Magnolia's Battle Tower directions
- Burnet's report unlocks the four Tapus and the Ultra Beasts in Sevii independently of the Sinnoh League. Captured encounters stay hidden. Other encounters in the Sinnoh League-gated group still need that victory.
- In TACTICAL and FREE, the PWT, Towers and Dome prefer an eligible Gigantamax Pokémon or the last eligible party member. Mega Stones and Z-Crystals stay equipped and prevent their holders from being picked. A team with no eligible Pokémon has no Dynamax ace.
- Magnolia now points players to the Battle Tower's FREE rules and that format's separate records.
- Automated regression coverage: before and after Burnet's report on a save without the Sinnoh League flag, a captured Tapu, and an encounter still gated by the league. Ace selection covers a teammate with a Z-Crystal, eligible Gigantamax priority and a team with no eligible Pokémon.
- Checks: ROM compiled (98.95%, CRC32 81C1005B), `make check-se` equivalent via `tools/sfr/se/check_project.py`: 0 problems, `make check TESTS=SE`: 91/91. Full in-game routes were not replayed.

## Pass 39: Hau's Z-Move practice and Lusamine's Nihilego dialogue
- Hau checks for the Z-Power Ring before offering the first practice battle. He directs the player to Kukui when the ring is missing. A Pokémon with a matching damaging move must be conscious and have PP left for that move.
- Lusamine acknowledges a caught Nihilego at Cape Brink and continues to give hints about the other Ultra Beasts. Her optional battle and reward remain available.
- Checks: ROM compiled (98.96%, CRC32 CB2C799C), project audit 0 problems, `make check TESTS=SE` 92/92. Regression test covers pending ring, fainted holder, depleted PP and a ready teammate. The two conversations were not replayed manually.

## Pass 40 — Safari Warden and post-Hoenn review

- The Fuchsia Safari Warden checks for Gold Teeth in the Bag and room for the Big Nugget. The exchange consumes the teeth and records completion only after the reward is added. An already completed exchange keeps its saved state.
- Prepared test in mGBA using the compiled script and Bag routines, with text and fanfares skipped. The pickup flag alone does not grant the reward. A full Items pocket leaves the teeth and the exchange pending. Freeing space allows the player to get exactly one Big Nugget. ROM CRC32 C42115B1. The project checker reported zero problems and all 92 SE tests passed.
- Repository-wide static coverage included 5,122 map script entry points, 1,579 maps, 4,546 warps, 9,014 object placements and 590 hidden items. The manual review focused on post-Hoenn progression, retryable ferry passes, Kanto and Sevii quest state, and the four Pokémon Mansion Hotel floors and Cinnabar's other maps. All 26 hotel warps had valid configured destination indices. Static coverage did not include a continuous playthrough.

### Findings from this pass

- **Hotel cellar and third floor.** The cook and Agatha direct the player to Victini even if the player visited Kanto first and has yet to beat the Sinnoh League. After capture, the cook updates his dialogue, but Agatha keeps pointing to the cellar. See `PokemonMansion_B1F_Frlg/scripts.inc`, `PokemonMansion_3F_Frlg/scripts.inc` and `SE_ShouldHideLegend` in `src/se_zquest.c`.
- **Hotel terrace rotation.** On continuing after a date change, the RTC updates the daily seed and clears daily battle flags. The saved map loads with the previous guest selection because the draw runs at the map transition. If the player battles a saved guest before leaving the floor and returning, the guest drawn for the new day can inherit the spent battle for that terrace slot. This path was traced in `src/clock.c`, `src/overworld.c`, `src/fieldmap.c`, the 2F map scripts and `src/se_hotel.c`. A full two-day save and reload in mGBA remains to be run.
- **Hidden Sinnoh items.** The map and collision data show no ordinary adjacent approach to the following items. Coordinates are zero-based. In-game collection attempts remain to be run.

| Map | Item | Coordinates |
|---|---|---|
| Old Chateau dining room | Honey ×3 | (2, 0) |
| Resort Area | Thunder Stone | (34, 16) |
| Eterna Forest | Insect Plate | (70, 1) |
| Route 210 North | Meadow Plate | (45, 3) |
| Route 214 | Big Mushroom | (32, 40) |

- Further collision candidates were found in Sunyshore City (Zap Plate), Route 208 (Star Piece) and Mt. Coronet 1F North (Energy Powder and Nugget). Verify interactions and access in mGBA before relocating these. The already reported Stark Mountain Ultra Ball remains a map edit for the user.

## Pass 41 — Victini and rotating NPCs

- Agatha and the cellar cook now match Victini's three encounter states. Before the Sinnoh League they continue with hotel dialogue. Once Victini appears, they give the cellar hint. After capture, they acknowledge that the guest is gone.
- The hotel, Saffron Dojo and Valor Lakefront restaurant now populate their daily rosters when entering or continuing from a save. Active saved objects pick up the freshly selected graphics before their sprites are recreated. The restaurant previously never called its graphics setup, so its visible diners could disagree with the trainers picked for a table.
- If the date changes while the player stays in one of these rooms, the NPCs direct the player to leave and return for the new roster. A stale hotel battle cannot consume a new day's slot. Returning on the same day preserves each venue's existing battle limits.
- Prepared checks in mGBA exercised the compiled dialogue branches for all three Victini states and the changeover dialogue at all three venues. Four automated regressions exercise map-load roster and sprite refresh and the hotel's battle flags. All 96 SE tests passed. The project checker reported zero problems. ROM CRC32 BACF6A41.
- The follow-up repeated the 5,122-entry script scan and screened the 3,205 warps in the imported Johto, Kanto, Sevii and Sinnoh map families for enclosed tiles. The flagged doors included scripted or one-way League and Trainer Tower transitions, dynamic or dummy exits, and elevator entries. No additional progression block was confirmed in that check.
- Object placements are left for the map-editing pass. In Porymap the additional coordinates are `SunyshoreCity_sinnoh` (63, 50), `Route208_sinnoh` (5, 15), `MtCoronet_1F_North_Room1_sinnoh` (8, 35) and (16, 50), and `StarkMountain_Room2_West_sinnoh` (18, 74).

## Pass 42 — Item payments and daily Sinnoh activities

- Bag removal subtracts the outstanding cost from each stack. Previously it attempted to subtract the original cost from every matching stack, so a charge of three Red Shards from stacks of two and five could consume five. An unaffordable payment still leaves every stack intact.
- The Solaceon News Press keeps the first species requested that day, even if the player sees new Pokémon, leaves the area or saves and continues. The daily rollover clears the request.
- All 21 honey tree scripts now track individual trees. Slathering another tree preserves earlier ones. Daily rollover makes the pending trees ready, and triggering an encounter clears that tree only. An older save's pending tree is recovered when revisited.
- Regression tests cover payment across stacks, the news request's daily reset and independent honey trees, including legacy save state. Hidden item coordinates from passes 40 and 41 are unchanged here.

## Pass 38: graphics of the Alola captains and the Galar and Paldea leaders (11 Dec 2026)
- New: `tools/sfr/se/convert_pwt_gfx.py` turns Oier's art (Alola, Galar and Paldea folders) into overworlds (9 frames of 16x32, own palette) and 64x64 front pics, with the same quantizer as `convert_alola_gfx.py`.
  - Overworld sheets drawn at 4x are reduced by 4; the 1x ones with 32x48 frames are halved.
  - Galar's front pics are cut from the strip of full-body sprites. Leon and the last figure, which has no overworld, are left out.
  - Paldea's are cut out of their stained-glass cards: the background is whatever can be reached from the card's edge without crossing the thickened dark outline, and the light or golden halo is then peeled off.
- 27 characters, each with an OBJ_EVENT_GFX_SE_*, a palette tag (0x1283-0x129D) and a TRAINER_PIC_SE_*:
  - Alola: Ilima, Kiawe, Sophocles, Molayne, Kahili.
  - Galar: Milo, Nessa, Kabu, Bea, Allister, Opal, Bede, Gordie, Melony, Piers, Marnie, Raihan, Avery, Klara.
  - Paldea: Katy, Brassius, Iono, Kofu, Larry, Ryme, Tulip, Grusha.
- Not used yet (expedition, PWT and visitors follow). Checked: the converted sheets and front pics, side by side with the art. The ROM grows by about 98 KB, to 99.24%. `make check-se`: 0 problems. ROM CRC32 3BB62665.

## Pass 39: seven trials in Sevii (11 Dec 2026)
- Seven trials, one per island, in any order after Kukui's introduction:

| Island | Map and place | Leader | What the trial asks | Battle | Reward |
|---|---|---|---|---|---|
| One | Mt. Ember | Kahuna Olivia | (as before) | Rock | One Island crystal (Normal/Fire/Rock trio) |
| Two | Cape Brink, by the beach at the entrance (11,36) | Sophocles, with Molayne (12,36) | Check his three sensors (north tip, west path, by the rocks), Molayne reads the results, then name the Pokémon behind the odd one (Oricorio) | Electric, Vikavolt @ Electrium Z, Lv. 60-63 | Electrium Z (was Cape Brink's item ball) |
| Three | Berry Forest | Mallow | (as before) | Grass | Grassium Z |
| Four | by Icefall Cave | Lana | (as before) | Water | Waterium Z |
| Five | Five Island town, by the harbor (11,13) | Ilima | Ask the lady who looks after the meadow (8,9) which Alolan Pokémon settled there (Rockruff) | Normal, Gumshoos @ Normalium Z, Lv. 60-63 | Ghostium Z (was Lost Cave's item ball) |
| Six | Ruin Valley, east entrance (45,11) | Kiawe | Look at the ring of scorched stones in the south (35,31), then name the type of the valley's Marowak (Fire and Ghost) | Fire, Alolan Marowak @ Firium Z, Lv. 61-63 | Groundium Z (was Ruin Valley's item ball) |
| Seven | Seven Island | Mina | (as before) | Fairy | Fairium Z |

- Z-Crystals: the 18 type crystals keep one source each.
  - Three item balls moved to the new trials: Electrium (Cape Brink) to Sophocles, Ghostium (Lost Cave room 4) to Ilima, Groundium (Ruin Valley) to Kiawe.
  - A save that already took one of them from its ball (FLAG_SE_ZC_*) gets a Bottle Cap from that trial instead.
  - A full Bag leaves the prize waiting: the next talk gives it (flags FLAG_SE_ZC_GOT_ILIMA/KIAWE/SOPHOCLES).
- Losing or leaving the trial keeps its progress (started, sensors checked, neighbour asked, ring seen), and the battle can be fought again.
- Burnet:
  - She lists the trials left, seven in all.
  - Her report, with the Tapus, the Ultra Beasts and Lusamine at Cape Brink, now needs the seven trials.
  - A save that already reported with four keeps everything it unlocked. Burnet then says three more friends came, lists the new trials left, and once the seven are done gives a closing word (FLAG_SE_ZQ_SEVEN_THANKED).
  - The wall map counts seven, and the captains' "talk to Kukui first" lines and Kukui's double-battle line no longer say "four".
- Kahili, of Alola's Elite Four, is on Bond Bridge near Three Island (93,10) after Kukui's introduction. She talks about birds that nest on the bridge pillars and, after the report, offers a battle (Flying, Lv. 66-68, any number of times).
- Molayne offers a battle (Steel, Lv. 65-67) after Sophocles' trial.
- New trainers: TRAINER_CAPTAIN_ILIMA/KIAWE/SOPHOCLES and TRAINER_ELITE_FOUR_MOLAYNE/KAHILI (Kanto ids 1523-1527, Smart AI).
- Played (headless mGBA, test ROMs):
  - Sophocles' whole trial: intro, the three sensors, Molayne's reading, the question, the battle won, the "done" line that only follows the prize.
  - Ilima's whole trial: intro, the neighbour's clue, the question, the battle won, the "done" line.
  - Kiawe's trial: intro and task, the ring's clue, the question, the battle won, the "done" line.
  - Burnet with four trials left to the report; an old save that reported four (new friends and the list); an old save with seven (closing word); a new save with seven (report).
  - Sophocles with the Electrium already taken from the old ball (Bottle Cap), and with a full Items pocket (prize waits).
  - Kahili's talk, offer, NO and battle start. Sophocles before Kukui's introduction (sends the player to One Island).
- Source: `test/se_zquest.c` (seven trials counted in any order, the sensors, Kahili hidden before the introduction). `make check TESTS="SE"`: 101/101. `make check-se`: 0 problems. ROM CRC32 418A073D.

## Pass 40: PWT, Galar, Paldea and Alola cups and a bigger World Cup (11 Dec 2026)
- Three new cups in the PWT lobby, after the Kalos one:
  - GALAR LEADERS CUP: Milo, Nessa, Kabu, Bea, Allister, Opal, Bede, Gordie, Melony, Piers, Marnie and Raihan (12; 7 drawn each edition). Prize: Galarica Wreath.
  - PALDEA LEADERS CUP: Katy, Brassius, Iono, Kofu, Larry, Ryme, Tulip and Grusha (8; 7 drawn). Prize: Booster Energy.
  - ALOLA TRIALS CUP: captains Ilima, Lana, Kiawe, Mallow, Sophocles and Mina, kahuna Olivia, and the Elite Four Molayne and Kahili (9; 7 drawn). Prize: N-Solarizer.
- Unlocks. The PWT had no unlock rule (every cup always open):
  - Galar and Paldea are open whenever the World Cup is, so always.
  - The Alola cup is listed only after Burnet's report (FLAG_SE_ZQ_REPORTED); old saves that already reported get it straight away.
- WORLD CUP: every new star joins the pool (Galar and Paldea leaders, the Alola captains and Elite Four, and Avery and Klara, World Cup only). The old entrants stay; the 15 rivals of an edition are always different.
- Teams (`tools/sfr/se/pwt_roster.py` = World team, `pwt_variants.py` REGIONAL = cup team, generated by `pwt_gen_data.py`):
  - Each new star has a cup team and a different World team (another ace or strategy, none of the six sets shared). Examples:
    - Nessa: Gigantamax Drednaw in the cup, rain with Kingdra in the World Cup.
    - Raihan: Gigantamax Duraludon in sand, Mega Garchomp in the World Cup.
    - Iono: Bellibolt in the cup, Mega Ampharos in the World Cup.
    - Kiawe: Incineroar with Firium Z in the cup, Mega Charizard X in the World Cup.
  - Mallow, Lana, Olivia and Mina get an Alola cup team (Lurantis, Wishiwashi, Alolan Golem and Granbull with their Z-Crystals); their old team stays their World team.
  - Leon keeps his Champions and World teams.
  - The 27 new stars have their own pre-battle, win and loss lines (easy chat, `SPEECH` in `pwt_variants.py`).
- Integration:
  - Facility classes FACILITY_CLASS_SE_ILIMA…GRUSHA in roster order, with their pic and class (Captain, Elite Four, Leader, Pokémon Trainer).
  - The region bits of the roster are u16 now (Paldea is bit 8). New cup values 7-9, so old saves keep their VAR_SE_PWT_CUP.
- Fixes found while testing:
  - Lobby hang. The Dome's random results tree and the Tower's opponent mons skipped every mon past FRONTIER_MONS_HIGH_TIER (849) at level 50. Those tiers are indices of gBattleFrontierMons, and the PWT list now has 1230 mons, so a PWT trainer whose six mons all lay past 849 made `GetRandomFrontierMonFromSet` loop forever: entering the lobby with a fresh save gave a black screen. The tier check is skipped in the PWT.
  - Prize flags. The Johto and Hoenn first-win prizes used flags 0x32E9/0x32EA, shared with the L menu's auto-run and infinite repel. They now have FLAG_SE_PWT_PRIZE_JOHTO/HOENN (0x2660/0x2661; an old save that already took them may get them a second time). The new cups use 0x2662-0x2664.
  - Rival's info card. The panel with the six Pokémon was the Dome's, with the arrows of its three; the PWT uses its own tilemap (`tourney_info_card_tilemap_pwt.bin`, from `tools/sfr/se/pwt_info_card_tilemap.py`) with a plain panel in an almost-white sky blue (BG palette 4).
- Played (headless mGBA, test ROMs; for the editions, the player's Pokémon kept level 100 and battled with the AI, test builds only):
  - Lobby menu with the three new cups: scrolling, cancel with B, choosing Paldea (cup and level-50 messages, rules menu).
  - Without the report the menu has no ALOLA TRIALS; with it, the cup is between Paldea and Champions.
  - One edition won of each new cup: Paldea (STANDARD, final against Katy, special prize), Galar (Piers, Nessa, Bea) and Alola (Komala, Electivire, Molayne's Excadrill). Also one World Cup won with the new guests (Avery in round 1, Hawlucha, Electrode; 10 BP).
  - Rival cards with the new sprites (Tulip, Kahili, Piers, Marnie, Opal, Melony, Avery, Viola) and the plain panel.
  - Saved and resumed tournaments: Galar TACTICAL, Paldea STANDARD and Alola FREE. After CONTINUE the active format is TACTICAL / STANDARD / FREE with the right cup (probe: format 1, cup 7; format 0, cup 8; format 2, cup 9). The resumed Galar tournament went on with Galar leaders (Bea, Nessa, Kabu).
- Source: `test/se_pwt_cups.c`:
  - every cup has enough different rivals for an edition;
  - the members of the new cups and of the World Cup;
  - cup and World teams differ;
  - the Alola unlock;
  - prize flags apart from the L menu;
  - a mon of each team can be drawn at level 50.
- `make check TESTS="SE"`: 107/107. `make check-se`: 0 problems. ROM 99.34% (about 216 KB free), CRC32 19605734.

## Pass 41: PWT visitors and the Battle Park's plans (11 Dec 2026)
- Visitors are PWT stars with no gym on the map. Maylene and Crasher Wake were tried first and replaced, since they stand in their own Sinnoh gyms. Each gives a greeting only, no battles. They are always there, in any order of regions, and stand off doors, counters and paths (checked against the collision map).
  - Kabu (Galar) in Celadon's restaurant (3,4), beside a table: Training on Cycling Road, a big meal after a run.
  - Kofu (Paldea) in Veilstone's department store 1F (12,6), by the right-hand display: Buying spices from every corner of Sinnoh for his seafood.
  - Iono (Paldea) outside Hearthome's Contest Hall (31,13), off the door (29,12): A report on Sinnoh's Contests for her channel.
- PWT line: before the player reaches Olivine City (next to Route 40 and the PWT, FLAG_SE_VISITED_OLIVINE_CITY) they talk of "a tournament in Johto"; after, they name their PWT cup (Galar or Paldea Leaders Cup).
- Battle Park (Sinnoh): a gentleman (14,24) says there are plans to turn the Battle Park and the PWT site in Johto into Battle Frontiers.
- Source: `data/scripts/se_visitors.inc`.
- Played (headless mGBA, test ROMs): the three talks before and after the Olivine flag (all lines, name bar), and the Battle Park gentleman. The Maylene/Wake version was played too before the swap; Kabu and Kofu use the same scripts with new texts (checked for width and colons, not replayed).

## Pass 42: Olivia in Ruin Valley, Kiawe on Mt. Ember's summit (11 Dec 2026)
- One trial per island is kept: Olivia moves to Six Island (where Kiawe was) and Kiawe to One Island (where Olivia was); the other five trials don't move.

| Island | Map and place | Leader | Trial | Reward |
|---|---|---|---|---|
| One | Mt. Ember summit, (10,14) beside the stairs, off the path to the Blacephalon encounter | Kiawe | Trial of flames: Kiawe shows the order of three fire vents (left (6,14), right (12,13), middle (8,13)), the player lights them in that order. A mistake puts them out (start again); the order can be shown again. Then his battle | Mt. Ember's crystal (One Island trio, Firium Z first); a Bottle Cap if it was already taken from the old item ball |
| Six | Ruin Valley, (21,25) by the Dotted Hole's ruins, off the door and the scientist | Kahuna Olivia | Read the two carved stone pillars beside the Dotted Hole's door (sun (23,24), moon (25,24); reachable with the cave closed), then answer what they show (the sun and the moon). Wrong answer or lost battle: try again | Her One Island crystal, as before (Rockium Z first) |

- Crystals:
  - Mt. Ember's item ball (45,27) is gone: Kiawe's reward reuses its source and flag (FLAG_SE_ZC_MT_EMBER_BALL).
  - Ruin Valley's Groundium Z is an item ball again at (35,31), the old dancing-ground sign is gone; a save that got it from Kiawe keeps it (same flag).
  - A full Bag leaves Kiawe's prize waiting (FLAG_SE_ZC_GOT_KIAWE).
- Old saves:
  - Olivia already beaten: She says the trial was passed, without naming another place, and gives a pending crystal.
  - Kiawe already beaten (Groundium Z): He gives Mt. Ember's crystal too, if its ball was never taken.
  - The ring-of-stones flag (FLAG_SE_ZQ_KIAWE_SAW_RING) is no longer used.
- Hints:
  - Burnet's list of trials and the "trials left" list name the new places.
  - Kukui adds, after the introduction, that Kiawe's trial on Mt. Ember is the closest, and that any order is fine.
  - Kiawe before the introduction tells where Kukui's house is (down in One Island town, west of the Pokémon Center).
- New flags 0x2636-0x2639: Olivia asked, sun read, moon read, vents lit.
- Played (headless mGBA, test ROMs):
  - Access: from Water Path into Ruin Valley, and from Mt. Ember's exterior up into the summit.
  - Kiawe:
    - Intro and demonstration; a failed sequence (middle vent first: "That wasn't the right order"), then left, right and middle lit (probe: vents 1, 2, 3).
    - His offer (NO, then YES), the battle won, the Firium Z received (trial, prize and Mt. Ember flags set).
    - With a full Items pocket: the battle won and the prize waiting.
    - A defeat with a weak party: whiteout, trial not set, vents still lit.
    - Before Kukui's introduction: The way to Kukui's house.
    - An old save that beat him and never took Mt. Ember's ball: Firium Z given.
  - Olivia:
    - First talk (go and look), second talk (reminder), sun and moon stones read.
    - A wrong answer, then the right one; the battle won and the Rockium Z received.
    - An old save that had beaten her with the prize pending: "You already passed my trial", Rockium Z given.
  - Not replayed: Kukui's new line in the introduction (checked for width).
- `make check TESTS="SE"`: 107/107. `make check-se`: 0 problems. ROM 99.35% (about 213 KB free), CRC32 78DA346C.

## Pass 43 — Saved Sevii maps, paused PWT brackets and visible fire vents

- Map version 6 refreshes the templates in the eleven locations changed by the expanded trials and visitors. Removed or replaced objects are dropped before rebuilding their sprites. Unchanged objects keep their saved state and positions. This prevents the old Cape Brink ball from starting Sophocles's dialogue and prevents the old Ruin Valley Kiawe from running the Groundium item script with a captain's flag.
- The continue path now resolves cloned objects' scripts from their source map. The previous loop replaced those scripts with the clone placeholders and read past the current map's object list. Regression coverage uses the Five Island border tree.
- When resuming the PWT, each saved simulation Pokémon is resolved against its trainer and cup using its slot within the old six-member team. The bracket, round, opponent selection and player team are kept. Tests cover a pre-expansion Leon World Cup team, repeated resume and the current table's six-member alignment.
- The summit's vents now light during the demonstration and as each correct input is made. A mistake or the end of the demonstration extinguishes them. The map load script reconstructs the saved or completed pattern without changing collision or elevation. The new lit metatile reuses the existing fire graphic.
- The combined bike description fits in the Bag and Shop. The save size tests now pin the intentional current layouts, with the existing migration tests continuing to cover older pockets. Save structures are unchanged in this pass.
- The ROM compiled with CRC32 8D390A48. The 111 SE tests passed. The project checker reported zero problems. The static script audit covered 5,137 entry points.

## Pass 44 — Wild encounters and Sinnoh daily sightings

- Great Marsh binoculars now select an actual species from the target area's current land table. The report stays consistent within each time band and can reflect nocturnal species.
- The Trophy Garden's featured encounter requires Backlot's daily flag. After the date rolls over, the regular table applies until the next announcement.
- Fishing checks that a map has an encounter header before reading it. Sweet Scent only starts a battle once a Pokémon has been generated. The land table in Violet City, which has grass and only empty slots, is covered by a regression test.
- If the second generation in a wild double battle fails, the first Pokémon remains available for a single battle. The check covers the Repel case.
- ROM CRC32 30E041ED. The 116 SE tests passed. The project checker reported zero problems. The static script audit walked 5,137 entry scripts.

## Pass 45 — Cinnabar trades, fossils and ship state

- Norma uses the shared NPC trade scripts for the Venonat-for-Tangela exchange. The trade table ID stays separate from the selected party slot. The post-trade animation buffers the actual received Pokémon's name, including for a PC selection. Wonder Trade uses its own result message.
- The Cinnabar scientist checks the Bag before offering to revive the Helix Fossil, Dome Fossil or Old Amber. A fossil already spent at another lab no longer appears as an option.
- Whiteout and the field-move exits clear the regional voyage state and destination along with the sailing flag. Continuing on land from an older save clears a stale voyage. Continuing aboard a regional ship still keeps the destination.
- In mGBA, Norma completed the exchange from the first and second party slots. Prepared continue cases covered stale land and local S.S. Tidal states, and a valid regional voyage. The smoke checks also covered the 38 room entrances and the interregional ship unlocks.
- ROM CRC32 678FDFBF. The link uses 33,339,388 of 33,554,432 ROM bytes, leaving 215,044 bytes. The 118 SE tests passed. The project checker reported zero problems.

## Pass 46 — Sevii expedition hints and Z-Move practice

- Burnet already introduced all seven trials. Kukui now repeats the number when he points to Kiawe, and the remaining trials are listed in island order.
- A legacy four-trial report still unlocks everything it did before. The wall map now shows any outstanding trials as well as Burnet's post-report sightings. The PWT names Burnet's Sevii report as the Alola cup requirement, and Gladion's hint about Lusamine is accurate both before and after the report.
- Hau accepts a matching status move with PP for Z-Move practice, as the battle engine does. The existing practice test now checks Z-Thunder Wave as well.
- Headless mGBA script checks covered fresh and legacy reports, the wall map before and after the remaining trials, and the report flag after all seven. ROM CRC32 A2C792C0. The linker leaves 215,012 bytes free. The project checker reported zero problems.

## Pass 47: PWT, Terastallization rules, Geeta, Alder and a trainer clean-up (12 Dec 2026)

- Rules:
  - Terastallization is allowed under **Tactical** (it is the battle's one gimmick, with Mega Evolution, Z-Moves and Dynamax) and **Free**; **Standard** forbids it (`SE_PwtTeraAllowed`, `CanTerastallize`).
  - In a PWT or format battle the Tera Orb always counts as charged; outside, it uses FLAG_SE_TERA_ORB_CHARGED (B_FLAG_TERA_ORB_CHARGED), recharged by HealPlayerParty.
  - The rules texts at the PWT desk and in the formats NPC name Terastallization; the rules screen lists the Tera Orb with the other three items.
- Trainers:
  - Geeta joins the Champions Cup (Glimmora with Tera Rock) and the World Cup (Kingambit with Tera Dark); the Paldea Leaders cup aces get a Tera Type too.
  - Alder joins the Champions Cup (now 11 champions, 7 per cup).
  - The roster keeps only champions, gym leaders, captains, kahunas, Elite Four, game characters and rivals. Retired (rank X, never picked, entries kept so saved brackets still resolve): Grant, Mary, Gaven, Beth, Albert, Jessica, Allen, Laura, Kelsey, Lucas (Kalos expert) and Miette.
  - Moved to the World Cup: Serena and Calem (X and Y rivals; Serena's Pancham is now an Absol with Absolite), Emma, Sina, Zuki and Palmer.
  - The generator accepts `TERA_<TYPE>` in a Pokémon's flags (`.teraType`); the PWT opponents without it never Terastallize.
- PWT clerk: 5 Tera Shards for 12 BP.
- Source: `test/se_pwt_formats.c` (Tera allowed outside Standard; Standard blocks it, Tactical counts it as the one gimmick, Free allows both) and `test/se_pwt_cups.c` (11 champions with Alder and Geeta, Geeta outside the Paldea cup, the World Cup with Serena, Calem and Palmer and without Grant or Miette).
- Not played: a PWT cup with Geeta or Alder, an opponent Terastallizing in a cup.

## Pass 48: Terastallization in Johto, Geeta and the Tera Shards researcher (12 Dec 2026)

- Geeta (her own overworld and battle sprites, by the author):
  - Johto Safari Zone gate (11,10): She came to see how the Paldean Pokémon the Academy donated are doing. She gives the Tera Orb (charged), explains Terastallization and offers a battle: Gogoat, Veluza, Glimmora (Tera Rock), levels 56-58. No whiteout; after a loss she asks for another try. A win sets FLAG_SE_TERA_GEETA_MET and she leaves the gate.
  - Blackthorn City (29,15), after the gate: A talk (FLAG_SE_TERA_GEETA_BLACKTHORN), then she leaves.
  - Route 26 (14,7), after the gate: A rematch (six Pokémon, Glimmora with Tera Rock, levels 66-68), then she leaves.
  - Her Johto battles use the place's own background, not the Champion room.
- Researcher at the gate (2,12), once the player has the Tera Orb: 10 Tera Shards of a chosen type as a gift, then a Tera Type change for 10 shards of the new type (eggs and fixed Tera Types refused).
- Battle Park: Leon's and Hop's exhibition battles use the Battle Frontier background instead of the Champion room.
- Flags 0x2670-0x2676, object flags 0x2680-0x2683. Trainers TRAINER_SE_GEETA_SAFARI (1919) and TRAINER_SE_GEETA_ROUTE26 (1920).
- Played (headless mGBA, test ROMs):
  - Gate: Geeta's whole intro with the new Academy lines, the Tera Orb given (probe: orb and charged), NO and then YES; the battle with her sprite, the gate's background, a Terastallized Mewtwo (Psychic). A win (MET); a loss with a weak party (no whiteout, LOST, "Ready for another try?").
  - Blackthorn talk (all pages, flag set).
  - Route 26: The rematch accepted, the battle on the route's background.
  - Researcher: Intro, the gift (10 Normal shards), Mewtwo's Tera Type changed from Psychic to Normal (probe), the same type again ("That's already its Tera Type"), cancel in the type menu ("Come back anytime", the gift kept for later).
  - Battle Park: Leon's battle and Hop's battle on the Frontier background.
- `make check TESTS="SE"`: 120/120. `make check-se`: 0 problems. ROM 99.37% (211,484 bytes free), CRC32 FE7E9678.

## Pass 49: each Game Corner has its own TM prizes (12 Dec 2026)

- Forum report (ModernSilver1): Celadon, Goldenrod and Veilstone shared the same prize clerk, and their TMs repeated Mauville's (Ice Beam, Thunderbolt, Flamethrower). Mauville's Thunderbolt also repeated Wattson's reward in the same city.
- Rule followed: No TM is offered by two Game Corners, and none is given out in the Game Corner's own region. TMs are reusable, so a second source added nothing.

| Game Corner | Prizes (coins) |
|---|---|
| Mauville (Hoenn) | TM84 Poison Jab 3,000, TM81 X-Scissor 3,500, TM35 Flamethrower 4,000, TM53 Energy Ball 4,000, TM79 Dark Pulse 4,000 |
| Celadon (Kanto) | TM13 Ice Beam 4,000, TM23 Iron Tail 3,500, TM24 Thunderbolt 4,000, TM30 Shadow Ball 4,500, TM59 Dragon Pulse 4,500 |
| Goldenrod (Johto) | TM29 Psychic 3,500, TM36 Sludge Bomb 3,500, TM80 Rock Slide 3,500, TM89 U-turn 4,000, TM71 Stone Edge 4,500 |
| Veilstone (Sinnoh) | TM61 Will-O-Wisp 3,000, TM75 Swords Dance 3,500, TM04 Calm Mind 3,500, TM90 Substitute 4,000, TM52 Focus Blast 4,500 |

- Goldenrod and Veilstone have their own clerk scripts (`data/scripts/se_gamecorner.inc`) and menus (MULTI_GAME_CORNER_TMPRIZES_JOHTO and _SINNOH); they reuse Celadon's confirmation and payment.
- The Goldenrod gentleman who "taught Ice Beam" now taught Psychic.
- TMs already bought stay in the Bag.
- Played (headless mGBA): Each clerk's menu with the new list. Mauville: Dark Pulse bought (coins 9,999 → 5,999) and a second prize. Goldenrod: Psychic (9,999 → 6,499). Veilstone: Will-O-Wisp (9,999 → 6,999). Celadon: The list with Dragon Pulse, Ice Beam bought.

## Pass 50: DexNav tells how to sneak up (12 Dec 2026)

- Forum report (Vodde): Every DexNav search ended in "moved too fast", even walking with the frame boost off.
- Played (headless mGBA, a probe reading the search position): The DexNav works as designed. Within 2 tiles of the Pokémon the player has to sneak (hold A while walking; with Auto Run too, pass 21). Within 4 tiles running or biking fails. Walking normally up to the Pokémon ended the search at 2 tiles; holding A from the start reached it and the battle started.
- Nothing in the game explained this. The message now says: "The Pokémon got away! / Up close, hold A while you walk to sneak up on it, and don't run." (checked on screen). The DexNav texts say "Pokémon" instead of "POKéMON".

## Pass 49: Game Corner TM prizes without duplicates (12 Dec 2026)

- Forum report (ModernSilver1): the Game Corners sold TMs found elsewhere, for example Thunderbolt at Mauville's Game Corner and from Wattson in New Mauville. Goldenrod and Veilstone also reused Celadon's list.
- Rule: no TM is offered by two Game Corners, and no Game Corner offers a TM given out in its own region. TMs already bought stay in the Bag.

| Game Corner | Before | Now |
|---|---|---|
| Mauville | Double Team, Psychic, Flamethrower, Thunderbolt, Ice Beam | TM84 Poison Jab 3,000, TM81 X-Scissor 3,500, TM35 Flamethrower 4,000, TM53 Energy Ball 4,000, TM79 Dark Pulse 4,000 |
| Celadon | Ice Beam, Iron Tail, Thunderbolt, Shadow Ball, Flamethrower | Same, with TM59 Dragon Pulse (4,500) in place of Flamethrower |
| Goldenrod | Celadon's list | TM29 Psychic, TM36 Sludge Bomb, TM80 Rock Slide (3,500 each), TM89 U-turn 4,000, TM71 Stone Edge 4,500 |
| Veilstone | Celadon's list | TM61 Will-O-Wisp 3,000, TM75 Swords Dance 3,500, TM04 Calm Mind 3,500, TM90 Substitute 4,000, TM52 Focus Blast 4,500 |

- Goldenrod and Veilstone use their own clerk scripts (`data/scripts/se_gamecorner.inc`) and menus (MULTI_GAME_CORNER_TMPRIZES_JOHTO and _SINNOH), with Celadon's confirm and payment steps. The Goldenrod gentleman now taught Psychic, not Ice Beam.
- Played (headless mGBA, test ROMs with 9,999 coins): The four menus. A purchase in each: Psychic in Goldenrod (6,499 coins left), Will-O-Wisp in Veilstone, Ice Beam in Celadon, Dark Pulse in Mauville (4,000 coins). NO at the confirmation also tried.

## Pass 50: DexNav message on getting too close (12 Dec 2026)

- Forum report (Vodde): tracking always ended with "moved too fast", even after switching to walking.
- Played with a probe in the search: Walking up normally ends the search 2 tiles from the Pokémon ("moved too fast"). Holding A while walking (creeping) reached the Pokémon and started the battle. Running within 4 tiles also ends it. So DexNav works, but nothing explained the A button.
- The message now reads "The Pokémon got away!" and then "Up close, hold A while you walk to sneak up on it, and don't run." The other DexNav messages use "Pokémon".
- Played: The new message after walking up normally (Route 101, Zigzagoon).
- Passes 49-50: `make check TESTS="SE"` 120/120, `make check-se` 0 problems. ROM 99.37% (210,704 bytes free), CRC32 17C3CE9C.

## Pass 51: PokéNav Travel Journal (12 Dec 2026)

- Access: a new JOURNAL button in the PokéNav menu, between the other options and SWITCH OFF. The button and left header were built from the existing PokéNav pixel font with `tools/sfr/se/make_journal_gfx.py`. With all six options, the menu uses a spacing of 18 px starting at 38. The world map's SELECT hint is unchanged.
- Screens (`src/se_journal.c`):
  - The journal opens on the NEXT OBJECTIVE card. When several main paths are open, Left and Right switch between them (`1/3`). Objectives in the player's region come first, then the others, then paths still missing a requirement.
  - B shows TRAVEL JOURNAL, with NEXT OBJECTIVE and the four sections and their active counts. A opens a list, and A again opens an entry's card. B goes back one level, and back to the PokéNav menu from the top.
  - A card shows the title, a counter or a DONE, LOCKED, DISCOVERED or AVAILABLE status, the region and place in capitals, and up to four lines of text.
  - Completed entries stay at the end of their list, in gray.
- Data (`src/se_journal_data.c`, `src/se_journal_side.c`): Everything is rebuilt from the save each time the journal opens, and reading it changes nothing.
  - Main Quests: Hoenn, from Mr. Stone's Letter to Norman's Johto Ticket, one step at a time.
    - Johto: the ship, the gyms in an order from Olivine, the Indigo League, then Prof. Elm.
    - Team Rocket's Return: the Goldenrod officer, then the seven stages, Bill's pass and the Silph Co. president.
    - Kanto: the ship or Magnet Train, Oak, the gyms from Vermilion, the rematch, Mt. Silver and Oak's lab.
    - Sinnoh: Birch's ticket while it's missing (LOCKED), the ship, Rowan, the gyms and the League.
    - Looker's Last Case.
    - Norman's epilogue, then MAIN STORY COMPLETE.
  - Side Quests: Mega Evolution (Steven at Petalburg), Kukui's Expedition (seven trials counted from their flags, the next one in Burnet's order, then the report and Kukui's battle), Magnolia's Research, Terastallization, Wally's Journey and Steven's Journey.
  - Helping People: Mr. Stone's Letter, Wattson's Request, Rydel's Errands, the Sick Miltank, the three Pokémon Center researchers, the Stolen Moon Stone, Restless Spirits, the Eevee Fan and the Old Chateau's TV.
  - Activities: Trick House, Battle Tents, Trainer Hill, Game Corners, Contests, Hoenn Safari Zone, Battle Frontier, World Tournament, Johto Safari Zone, Tera Types, Type Master, Fossil Revival, Kanto Safari Zone, Mansion Hotel, Super Contests, Great Marsh, Battle Tower, Battle Park and Wonder Trade.
    - Wonder Trade lists the Pokéfans ready today, from the state the Pokéfans themselves use.
    - A known place that isn't open yet is shown as DISCOVERED or LOCKED: the Battle Frontier without the S.S. Ticket, Trainer Hill before the League, the Battle Park before Magnolia.
- Discovery: Each entry appears when the game introduces it. Examples: Elm's PASS (with his news about the Magnet Train, Birch's call and the officer), the Basement Key, Rydel's errands, the quest vars.
  - Where nothing recorded the introduction, a flag is now set by that dialogue: `include/constants/flags_se_journal.h`, 0x2684-0x268D, in the extended block. Covered: the Goldenrod officer, Looker before the League, the three researchers, the Moomoo twins or Miltank, the Rotom collector, the Eevee fan, any Wonder Pokéfan and the Type Master.
  - Old saves rebuild their entries from the quest vars and items they already have. Badges count as proof: a save with six Hoenn badges goes straight to Mt. Pyre even if it never set a side flag. Johto, Kanto and Sinnoh skip their arrival steps once a gym badge of that region exists.
- Not included, on purpose:
  - Surprise encounters: the Oro and Lucas rival ambushes, Geeta's later appearances, Lusamine, Gladion and the Tapus.
  - The vanilla Hoenn trades and small favors.
- Played (headless mGBA, test ROMs prepared through the new-game hook; the old-save cases set only the pre-journal flags and vars):
  - The PokéNav menu with JOURNAL. Open and B back to the menu (fixed: the PokéNav frees `free2` before `free1`).
  - Hoenn before and after the Letter: "Deliver the Letter to Steven…", then Brawly. Mr. Stone's card changes from the request to the report.
  - Johto League cleared without Elm's PASS: only "Visit Prof. Elm". With the PASS: three objectives (Rocket, Kanto, Sinnoh LOCKED with Birch's ticket).
  - The Goldenrod officer, played: The objective before talking to him, his dialogue, then "Look for the Rocket executive at Slowpoke Well".
  - Kanto and Sinnoh both started, in Jubilife: Sinnoh first. In the Sevii Islands with the Rocket case at stage 5: Bill's pass first.
  - Kukui with Mina and Mallow won: 2/7, Kiawe next.
  - Mid-Hoenn: Wally's house, Mega Evolution, Wattson's report step, Rydel 1/2 with the Acro errand, Trainer Hill DISCOVERED, Battle Frontier LOCKED, Wonder Trade.
  - Main story complete: NEXT OBJECTIVE shows MAIN STORY COMPLETE, and Main Quests lists everything DONE.
- Finding: a static 2.3 KB array in the journal tests made two double-battle experience tests hang. Explained and guarded in pass 53.
- Source: `test/se_journal.c`, 4 tests.
  - Rocket's appearance and the officer.
  - Kukui's count with trials out of order.
  - Wattson's three states.
  - An old save with six badges.
- Text: Every line fits 208 px (checked with the font widths).
- Size: ROM 33,343,728 → 33,370,488 bytes (+26,760). 184 KB stay free.

## Pass 52: Serena, Calem, Emma, Sina and Zuki leave the PWT (12 Dec 2026)

- They used generic trainer sprites, so they leave the PWT. They are retired like the generic trainers of pass 43: rank X, no team, never picked. Their entries stay so saved brackets still resolve. Palmer stays in the World Cup.
- `test/se_pwt_cups.c`: The World Cup picks none of the five.

## Pass 53: IWRAM stack room (12 Dec 2026)

- Cause of the hang seen in pass 51: Test globals go to IWRAM, not EWRAM. The 2.3 KB array pushed the end of `.iwram.bss` up to 0x03007774, so only 1.7 KB was left for the system stack, which starts at 0x03007E40 (`crt0.s`, IWRAM_END - 0x1C0). The AI double-battle path of the two experience tests then ran the stack into the variables. The malloc state was overwritten and the heap check failed. No battle code writes out of bounds.
- Measured with arrays of 1,152, 1,728 and 2,304 bytes: The tests pass with 2,316 bytes of stack and fail with 1,740. So this path needs about 2 KB, test runner frames included. The largest frames: `BattleAI_DoAIProcessing_PredictedSwitchin` (464 B), `GetMostSuitableMonToSwitchInto` (292), `BtlController_HandleGetMonData` (288), and in tests only `TestRunner_Battle_RecordMessage` (560).
- The game: The ROM's `.iwram.bss` ends at 0x03006E60, which leaves 4,064 bytes of stack, about twice what this path needs. The bug didn't happen in play.
- Guard: Both linker scripts (`ld_script_modern.ld`, `ld_script_test.ld`) now refuse to link if less than 3 KB is left for the stack ("IWRAM is too full: less than 3 KB left for the stack"). Checked: The 2,304-byte array now fails to link instead of corrupting memory. The ROM and the test build link normally.
- Journal: New side quest "The GS Ball" (from the Ruins of Alph to the Ilex Forest shrine; done once the shrine's event is over).

## Pass 54: Pre-release check of the Travel Journal and the new prizes (12 Dec 2026)

- Walkthrough (temporary test, not committed): The story flags and vars were set one milestone at a time, in story order, and every entry the journal builds was printed. That covered 47 steps:
  - Hoenn, from the PokéNav to Norman's ticket, every badge and team event included.
  - Johto: the ship, three gyms, then all eight, the League and Elm.
  - Kanto: Oak, the gyms, Blue's gym, the rematch and Mt. Silver.
  - Sinnoh: Birch's ticket, the ship, Rowan, the gyms and the League. Then Looker and the closed cases.
  - Every NEXT OBJECTIVE matched the next event that actually unlocks progress. No step sends the player back.
- Facts checked against the scripts and fixed:
  - Trick House: It's in the middle of Route 110 (y=67 of 100, closer to Slateport). It now reads "between Slateport and Mauville".
  - Battle Frontier: Dad gives the S.S. Ticket at home after the League, sent by Mr. Briney. Mom only hands it over later if the Bag was full. The card reads "Your dad has it for you at home in Littleroot Town".
  - Viridian Gym: It opens with the other seven Kanto badges (`ViridianCity_EventScript_TryUnlockGym`). The card says so.
  - Steven's Kanto stop is outdoors in Pewter City, not inside the museum.
  - Looker's reminder before the Sinnoh League no longer takes a NEXT OBJECTIVE slot. The Sinnoh entry already points to the League.
- Checked and correct: Cinnabar Gym is open (`se_postgame.inc` sets the Secret Key flag). Wally's last stop is Verdanturf (his own words). Whirlpool needs badge 7, but no gym in the suggested order requires it. Kukui's house, the Volunteer House, the Old Chateau collector and the researchers' Pokémon Centers match their map objects.
- Played (headless mGBA):
  - A save with every section full: four objectives switched with Left and Right, and each list scrolled to its end with the arrows. The last entry of each section opened: Johto DONE, Terastallization DONE, Restless Spirits DONE, Battle Park LOCKED, Wonder Trade "Ready now: Slateport, Goldenrod".
  - Celadon's TM59 Dragon Pulse bought (4,500 coins). All five Celadon prizes have now been seen in the menu, and one purchase per Game Corner was made in pass 49.
- Text: Every journal line fits 208 px, and no card has more than four lines.

## Pass 55: Gym statues and Gold's name (12 Dec 2026)

- Forum request (Atis1990): The gym statues should list the other trainers who beat the leaders.
  - Kanto, seven gyms: "Red, Blue" before your win, "Red, Blue, {PLAYER}" after (Blue through `{RIVAL}`, as before). Viridian, Blue's own gym, keeps "Red".
  - Johto, eight gyms: "Gold" before the badge, "Gold, {PLAYER}" after. The statue first read only the gym's name.
  - Sinnoh, eight gyms: "Barry, Lucas" before the badge, "Barry, Lucas, {PLAYER}" after.
- The Johto rival's in-game name is Gold everywhere: his trainer entries (`trainers_se_johto.party`), his lines in New Bark and in the postgame, his mother's line and the house sign. "Oro" was the Spanish name.
- `make check-se`: 0 problems. The new lines fit 208 px.

## Pass 56: Hoenn hints and the ancient orbs (14 Dec 2026)

- Source (hints of the regions to come; existing NPCs, new lines only):
  - Norman (Petalburg Gym, after the League rematch talk): he trained in Olivine City before the family moved to Hoenn.
  - Mauville Pokémon Center: a businessman from Goldenrod talks about the Slateport ferry reaching Olivine someday. A second visitor says Prof. Birch got a letter from Prof. Rowan of Sinnoh.
  - Dewford Town: the islander's grandpa remembers ships from Alola that sailed on to the Sevii Islands.
  - Devon Corp. 1F: after the goods are recovered, Silph Co. of Kanto is named as Devon's rival, with its own thieves.
- Source (Primal Reversion): The Mt. Pyre summit old woman, after the orbs are returned, gives the Red Orb once Groudon has been faced (`FLAG_DEFEATED_GROUDON`) and the Blue Orb once Kyogre has been faced. New flags `FLAG_SE_RECEIVED_RED_ORB` 0x268E and `FLAG_SE_RECEIVED_BLUE_ORB` 0x268F (free slots of the Johto extended block, kept by old saves). A full Bag keeps the orb for the next visit.
- Journal: New side quest "The Ancient Orbs" (Mt. Pyre). It appears after facing Groudon or Kyogre and is done once every orb owed has been given.
- Played (headless mGBA): Mt. Pyre summit with both legendaries faced. The old woman gave the Red Orb, then the Blue Orb, then said her usual line. (Source: the received flags stop a second gift.)
- Prepared: Primal Reversion itself is the expansion's hold effect (`HOLD_EFFECT_PRIMAL_ORB`), covered by its own battle tests.
- `make check-se`: 0 problems. Every new line fits 208 px.

## Pass 57: May and Brendan late in Hoenn (14 Dec 2026)

- Source (new rival scenes on existing maps; new flags in `flags_se_hoenn.h`, free block 0x26A0-0x26EF):
  - Mossdeep City, outside Steven's house: from HM08 Dive until the player talks to them. The rival heard about the Space Center and gives 5 Dive Balls, then flies off. A full Bag keeps the gift for later.
  - Ever Grande City, in front of the Victory Road entrance: with eight badges, before the Hall of Fame. One last battle (YES/NO; NO keeps them waiting). Teams follow the Lilycove ones: four Lv46 Pokémon plus the ace starter Lv48 holding its Mega Stone (Swampertite, Sceptilite or Blazikenite), two Full Restores. They fly off after the battle.
  - The six teams use the unused trainer slots TRAINER_CINDY_2, TERRY, LUCAS_2, MIKE_1, AMY_AND_LIV_3 and GINA_AND_MIA_2 (no script, rematch table or map referred to them). Old saves never set their trainer flags.
  - Both objects are hidden by `SE_HOENN_IsObjectHidden` (`src/se_hoenn.c`), and always after the Hall of Fame.
  - Birch's Lab, postgame: the rival's Battle Frontier line now asks about the player's family in Johto.
- Played (headless mGBA, male player, May):
  - Mossdeep with HM08: May's lines, 5 Dive Balls to the Poké Balls pocket, fly-away; she is gone afterwards.
  - Ever Grande with eight badges and Torchic as starter: YES, the battle starts (five Poké Balls on her side), the win text and her parting lines, then fly-away. The Victory Road entrance is free.
- Prepared: Brendan's lines and the Treecko/Mudkip teams use the same branches.
- `make check-se`: 0 problems. Every new line fits 208 px.

## Pass 58: Zinnia and the meteoroid (14 Dec 2026)

- Source (after the Hall of Fame, on existing maps; a short take on the Delta Episode that keeps Emerald's story, where Rayquaza already came down over Sootopolis):
  - Meteor Falls 1F, by the Route 114 entrance: Zinnia, a Draconid Lorekeeper, warns of a meteoroid and battles (Lv60-64: Whismur, Altaria, Noivern, Tyrantrum, Goodra, Salamence).
  - Mossdeep Space Center 1F: she explains that only Rayquaza can stop it and asks the player to meet her at Sky Pillar.
  - Sky Pillar top, in front of Rayquaza: second battle (Lv68-72, Salamence holds Salamencite). Then Rayquaza flies up (if it is still there, it leaves and comes back, so it can still be caught), the camera shakes, and the meteoroid is gone. Zinnia gives a Meteorite (Deoxys's form item; the story ones go to Cozmo and Bill) unless the player already has one. She mentions Dragon Ascent and the Fallarbor Move Tutor for Mega Rayquaza.
  - Epilogue: the Space Center scientist (left, 1F) tells of a signal that fell toward Birth Island and sends the player to Prof. Cozmo (Aurora Ticket, already given after the League).
  - New: Zinnia's overworld and battle sprites (from the user's art: 2x sheet scaled to 16x32 frames, 15 colors), OBJ_EVENT_GFX_SE_ZINNIA, TRAINER_PIC_SE_ZINNIA, trainers TRAINER_SE_ZINNIA_METEOR_FALLS 1921 and _SKY_PILLAR 1922 (free Johto ids). Flags 0x26A2-0x26A5, objects 0x26B2-0x26B4 (`SE_HOENN_IsObjectHidden`).
  - Journal: side quest "The Falling Star", from the Hall of Fame (points to Meteor Falls) to Birth Island.
- Played (headless mGBA):
  - Meteor Falls after the Hall of Fame: her lines, the battle, she leaves.
  - Space Center: her six lines, she leaves.
  - Sky Pillar with Rayquaza present: battle won, "Call it with me", Rayquaza leaves and returns, Meteorite received in Key Items, farewell, she leaves.
  - The test screens darken gradually because the day/night tint follows the host clock (evening); not a script effect.
- Prepared: the path where Rayquaza was already caught (no object; "a roar answered from far away"), the Meteorite skipped when one is in the Bag, and the scientist's epilogue line.
- `make check-se`: 0 problems. Every new line fits 208 px. ROM free space: 122,900 bytes.

## Pass 59: The Seventeen Plates (14 Dec 2026)

- Source:
  - Celestic Town ruins: after "Echoes of Mt. Coronet", Cynthia tells the legend of the seventeen Plates and gives the Pixie Plate (the one missing from Sinnoh's maps). Later she counts the player's Plates (`SE_CountPlates`: Bag or held by the party) and, with all seventeen, sends the player to the Hall of Origin.
  - Hall of Origin: with every Plate, talking to Arceus (before its battle) or to the spot where it stood makes the Plates resonate and gives the Adamant Crystal, Lustrous Globe and Griseous Core (Origin Formes of Dialga, Palkia and Giratina). Arceus stays as before.
  - Flags `FLAG_SE_PLATES_STARTED` 0x3234 and `FLAG_SE_PLATES_REWARD` 0x3235 (free Sinnoh flags).
  - Journal: side quest "The Seventeen Plates" with a 0/17 counter.
  - Cynthia's "Echoes of Mt. Coronet" lines now use the name bar; her old closing line was replaced by the Plates quest.
- Played (headless mGBA):
  - Celestic ruins with sixteen Plates: intro, Pixie Plate received, goal; talking again gives "All seventeen Plates!".
  - Hall of Origin with all seventeen: the Plates resonate, the three items go to the Items pocket, then the Arceus battle starts as before.
- Prepared: the counter line with fewer Plates, the empty spot after Arceus is gone, and a full Bag.
- `make check-se`: 0 problems. Every new line fits 208 px.

## Pass 60: The Dreamer class and the Mysterious Sisters (14 Dec 2026)

- Source:
  - New trainer class Dreamer (TRAINER_CLASS_DREAMER, prize 4, Dream Ball), with the user's overworld and battle sprites (2x art scaled to native size, 15 colors): OBJ_EVENT_GFX_SE_DREAMER, TRAINER_PIC_SE_DREAMER.
  - Route 120, east of the bridge: Dreamer Alice (Munna 33, Jigglypuff 33, Chimecho 34), a normal trainer with sight 4.
  - Mt. Pyre slope, on the way to the summit: the Mysterious Sisters, Hex Maniac Luna (Shuppet, Misdreavus Lv35) and Dreamer Stella (Munna, Spoink Lv35). Talking to either starts a two-trainer double battle; with fewer than two Pokémon able to fight, Stella says so. They do not block the path.
  - Trainers TRAINER_SE_DREAMER_ALICE 1923, TRAINER_SE_HEX_MANIAC_LUNA 1924, TRAINER_SE_DREAMER_STELLA 1925 (free Johto ids).
- Played (headless mGBA): Route 120, Alice sees the player, her intro and the battle start. Mt. Pyre, the sisters' lines (the name bar switches between Luna and Stella), the double battle against both, the prize, then their after-battle lines.
- Prepared: the "two Pokémon" refusal.
- `make check-se`: 0 problems. Every new line fits 208 px. ROM free space: 116,212 bytes.

## Pass 61: Hall of Origin stays open for the Plates (14 Dec 2026)

- Bug found while explaining pass 59: once Arceus was caught (`FLAG_SN_DONE_ARCEUS`), the Spear Pillar altar only said it was quiet, so a player who caught Arceus before gathering the Plates could never reach the Hall of Origin for the reward.
- Source: `SE_EventScript_SpearPillarAltar` now still offers the stairway after Arceus while the Plates quest is open (started, reward not yet given). Otherwise it stays quiet as before.
- Played (headless mGBA): Arceus already caught, all seventeen Plates. The altar offers the stairway, the warp leads to the Hall of Origin, and the spot where Arceus stood makes the Plates resonate and gives the three items.
- Note: seventeen is the count for the expansion: sixteen Plates plus the Pixie Plate. The Blank Plate of Legends: Arceus (the 18th) does not exist as an item in pokeemerald-expansion.
- `make check-se`: 0 problems.

## Pass 62: Journal tests for the new quests (14 Dec 2026)

- `test/se_journal.c`: three new tests. "The Falling Star" goes through its five steps. "The Ancient Orbs" is owed after Groudon or Kyogre and done once each orb owed is given. "The Seventeen Plates" counts Plates in the Bag and one held by a party Pokémon, up to 17 and done.
- `make check TESTS="SE journal"`: 11/11 pass.
- Not in the journal on purpose: the rival scenes in Mossdeep and Ever Grande (they stand on the main path), the new hint lines, and the Dreamer trainers (ordinary trainers).

## Pass 63: Dreamers in every region (14 Dec 2026)

- Source: eight more Dreamers (user's request), ordinary trainers (sight 3, looking around) on existing maps, with teams on sleep, dreams and the moon. Levels follow each route's trainers.
  - Hoenn, Route 114: Lucy (Swablu, Lunatone, Kirlia; Lv22-23), near Meteor Falls.
  - Johto, Route 34: Ivy (Hypno, Togetic, Jumpluff, Xatu; Lv52-53), where Drowzee appear at night. Route 38: Clara (Noctowl, Misdreavus, Jynx; Lv53-54).
  - Kanto, Route 11: Belle (Snorlax, Wigglytuff, Hypno; Lv54-55), next to the sleeping Snorlax. Route 3: Selene (Clefable, Mr. Mime, Slowbro; Lv54-55), before Mt. Moon.
  - Sevii, Three Island's Bond Bridge: Melody (Hypno, Xatu, Slowking; Lv57-58), recalling the Berry Forest Hypno.
  - Sinnoh, Route 218: Nina (Drifblim, Chimecho, Clefable, Togekiss; Lv71-72), about the Canalave nightmares and Cresselia. Route 210 South: Aurora (Mismagius, Bronzong, Gardevoir; Lv71-72), in the fog.
  - Trainers TRAINER_SE_DREAMER_LUCY..AURORA, ids 1926-1933 (free Johto ids). Spots picked away from other objects and paths, checked on the collision map.
- Played (headless mGBA): Route 34, Ivy sees the player, her intro and the battle start.
- Prepared: the other seven use the same script shape.
- `make check-se`: 0 problems. Every new line fits 208 px.

## Pass 64: Journal coverage check and regional legend counters (14 Dec 2026)

- Checked every Super Emerald script file (`data/scripts/se_*.inc`) against the journal. Every quest and side story has an entry: the four main stories, Rocket and Galactic cases, Wally, Steven, Kukui, Magnolia, Geeta, the Mega Ring, the GS Ball, Mt. Coronet, the Plates, Zinnia, the ancient orbs, the requests, Moomoo, the museum thief, the spirits, the Eevee fan, the Rotom collector, Rydel, Wattson, Mr. Stone and the activities.
- Gap found: the journal named only 19 legendary Pokémon, while 72 more wait on the maps (the SE legends added across the regions, the Sinnoh lake trio, Heatran, Regigigas, Cresselia, Darkrai and others, the roaming beasts, Latias and Latios, Solgaleo and Lunala).
- Source: five counters in the Legendary section, "Legends of Hoenn" (18), "Johto" (25), "Kanto" (15), "Sevii" (21) and "Sinnoh" (29). Each counts the Pokédex catches of the legendaries met on that region's maps; the Galarian birds count by their own catch flags, since they share Kanto's Pokédex numbers. A counter shows from the region's arrival (Hoenn: the Hall of Fame) or from its first catch, and is done when the region is complete. No hints are given, only the number.
- `test/se_journal.c`: new test for the counters. `make check TESTS="SE journal"`: 12/12 pass.

## Pass 65: Full bug sweep (14 Dec 2026)

Method: the full automated suite first, then static checks over the whole game that catch whole classes of bugs at once, then mGBA runs of the new paths not yet played.

- Full test suite (`make check`, 6,213 tests): 5,790 pass, 3 failed, plus the known and to-do ones. The three failures, now fixed:
  - TM93's Bag description was 113 px wide on its first line (limit 102). It now reads "Tera Blast. Its / type becomes the / user's Tera Type."
  - `test/save.c` still had the old sizes of PokemonStorage (Box 15, packed storage that loads older saves) and SaveBlock3 (the graphical start menu's order, validated on load). Both changes were deliberate and keep old saves working; the constants now match, with a note.
- Static sweeps (no new problems found):
  - Text widths on every line of every script with the speaker name bar taken into account and {PLAYER}/{RIVAL} at full length: nothing over the 216 px window except two debug-menu lines.
  - Script labels that run on into text data: none (the eight hits were mart lists and `.align` lines).
  - Flags with no real value used in conditions: none (every FRLG fallback has a Kanto value).
  - Duplicate item-ball flags: only the intended `FLAG_SE_DUPLICATE_ITEM_REMOVED` balls.
  - Trainers with sight whose script does not start a battle: only the Battle Pyramid and a Space Center grunt (vanilla).
  - New objects on blocked tiles or on top of other objects: none. Objects outside their map belong to the HGSS maps' cross-border views (Route 26, National Park and others), as imported.
- Played (headless mGBA): Brendan's last battle at Victory Road (female player, Mudkip team): his lines, the battle and the fly-away.
- Reruns: "Item descriptions", "SaveBlock" and "PokemonStorage" tests pass.
- `make check-se`: 0 problems. ROM free space: 112,076 bytes.

## Pass 66: Move cards in the summary's type colors (15 Dec 2026)

- Source (`src/se_battle_presentation.c`, `graphics/battle_interface/modern/move.png`), following the user's reference sheet:
  - The type colors are now the fill colors of the type icons on the Pokémon summary screen, read from `graphics/types/move_types_*.pal`. The move details badge uses them too. Fighting is red, Electric yellow and Ice pale cyan, so similar types no longer share a color.
  - New card art (88x24): an outline, a white ring and a raised body in the type's color, lighter on top and darker below, with a white name box and a shaded bottom.
  - The selected card changes as a whole: a flat pastel version of its type with a white name box and an outline in the type's color. Unselected cards stay raised and saturated.
- Played (headless mGBA): the move menu with Psychic, Fire, Ice and Fighting moves. Each of the four cards selected in turn; the name stays readable and the details badge matches.
- `make check-se`: 0 problems. ROM free space: 109,724 bytes.
