# Clues from the European cheat codes

Source: Gecko codes for the PAL game (RYOPA4) by Bully@Wiiplaza.
We do not have the PAL executable, so PAL and USA (RYOEA4) spots are paired by instruction and context only.
Addresses do not carry over: the offset between versions differs from code to code.

| Code | PAL address | USA counterpart | Certainty | What it says |
|---|---|---|---|---|
| Inf. Money | 800CA780 | 800CB840, CCardShop_StoreToSave+0x8C | strong: `stw r3, 0x878(r30)` is identical and the only such instruction in the USA game | save slot +0x878 (`dp`) is the money |
| Inf. Action Points | 800367C4 | probably RacerDuel_Update, near 80032C20 | likely: loads +0x124, but the registers differ | +0x126 (`dCounter`) is the action points; the code writes 12, our maximum |
| Inf. LP | 8003EA10 and 80036810 | first part not settled; second probably 80032C64 | field likely, place open | +0x124 is a life point field; the code writes 9999, our maximum. Here it is `prevLifePoints`, `lifePoints` is +0x122 |
| Time Stop / Double Speed / Max Time | 800565BC, 800565C0 | 8004DCA0 (RaceRanking.frame) or 8004EA68 (RaceRanking.time[0], time attack) | one of the two | `addi r0, r3, 1` then `stw r0`: the race clock counts frames |
| No action points by speed | 80036A7C | probably RacerDuel_AddDGauge (called by Racer_Update) | guess | nop only, nothing to compare |
| No scrolling card text | 80073728 | not found (RaceCardHud_Update scrolls the text) | open | nop only |
| Attack ON does not flash | 8003E934 | not found | open | nop only |

Result: the codes agree with names we already had. No name was changed.
