/*
Copyright (C) 2026 alexeytihomirov

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef DEMO_MULTIPOV_H
#define DEMO_MULTIPOV_H

#include <stdint.h>

/*
 * One multi-POV recording per server (sv_demoMultiPov 1). Rather than tap a client's outgoing
 * messages, the server builds a plain protocol 91 .dm_91 of its own from its world state, once
 * per server frame:
 *
 *   - the gamestate's clientNum is a slot no player has (sv_maxclients), with its own CS_PLAYERS
 *     row as a spectator;
 *   - every entity a client could be sent, with no PVS test;
 *   - the playerState of the followed player (the lowest slot in the game) as a follow spectator
 *     gets it, or a free spectator at the intermission point while nobody plays;
 *   - the server commands that go to everyone and to the followed player.
 *
 * It goes through demos.c's DEMO_MULTIPOV_SLOT, so it is cut, flushed and reported like any
 * other segment, and with sv_demoStream through stream.c's STREAM_MULTIPOV_SLOT. Game thread
 * only, all of it.
 */

/*
 * sv_demoMultiPovChannel 1 adds a player data channel: every in-game player below slot 32 gets
 * two ET_INVISIBLE entities, numbered 1021 - 2c and 1020 - 2c for client c, that carry what the
 * followed player's playerState shows but no entity does (ammo, stats, persistant, powerups),
 * so a viewer of the file can show any player's numbers. The client game does not draw
 * ET_INVISIBLE entities. Layout, version 1, per entity:
 *
 *   modelindex2 0xFB (the tag), frame 1 (the version), clientNum c, generic1 the page (0 or 1)
 *   24 values as floats, in pos.trBase, pos.trDelta, apos.trBase, apos.trDelta, origin,
 *     origin2, angles, angles2 (three each):
 *       page 0: ammo[0..15], stats[0..7]
 *       page 1: stats[8..15], persistant[0..15]
 *   9 values as integers, in pos.trTime, pos.trDuration, pos.gravity, apos.trTime,
 *     apos.trDuration, apos.gravity, time, time2, jumpTime:
 *       page 0: powerups[0..8]
 *       page 1: powerups[9..15], pm_flags, eFlags
 *   page 0: weapon in weapon, weaponstate in legsAnim. page 1: pm_type in weapon.
 *
 * A player whose two numbers a real entity holds is left out while it does.
 */
void MultiPov_Init(void);

// Once per server frame, after G_RunFrame and the game event poll. Both builds.
void MultiPov_Frame(void);

// A server command as it goes out, after the server_command dispatch. slot is the client it is
// for, -1 for everyone. Python builds only, since only they hook SV_SendServerCommand.
void MultiPov_ServerCommand(int slot, const char* text);

// The sequence number the recording's next block will carry: what a client's
// netchan.outgoingSequence is to its own demo. Python reads it as DemoStatus.next_seq.
int32_t MultiPov_NextSeq(void);

#endif /* DEMO_MULTIPOV_H */
