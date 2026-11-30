#ifndef MIKUPAN_MIKUPAN_AUDIO_BUS_H
#define MIKUPAN_MIKUPAN_AUDIO_BUS_H

#include "typedefs.h"

#ifdef __cplusplus
extern "C" {
#endif

u_int MikuPan_AudioGetRevision(void);
void MikuPan_AudioBumpRevision(void);
float MikuPan_AudioGetMasterScale(void);

/* 5.1 output (the PS5 build's; 0 elsewhere): whether it is wanted. */
int MikuPan_AudioSurroundWanted(void);

/* 5.1: where a placed sound is, for the mixer. rot is the angle the game
 * pans by (SeCmdGetAngle: the source's bearing from the camera less the
 * camera's, 0 ahead, +-pi behind).  A sound effect slot (0..23, SPU core 1
 * voice slot) gets it directly, or 0 for an unplaced start; the ADPCM
 * channel's is held until its next play or position command. */
void MikuPan_SurroundSeAngle(int slot, float rot);
void MikuPan_SurroundSeUnplaced(int slot);
void MikuPan_SurroundAdpcmAngle(float rot);
void MikuPan_SurroundAdpcmCommand(int channel);

#ifdef __cplusplus
}
#endif

#endif
