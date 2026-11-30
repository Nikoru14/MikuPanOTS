#include "mikupan/mikupan_audio_bus.h"

#include "mikupan/mikupan_config.h"
#include "mikupan/mikupan_utils.h"
#include "iop/se/voice.h"

#include <math.h>

static u_int g_mikupan_audio_revision = 1;

u_int MikuPan_AudioGetRevision(void)
{
    return g_mikupan_audio_revision;
}

void MikuPan_AudioBumpRevision(void)
{
    g_mikupan_audio_revision++;
    if (g_mikupan_audio_revision == 0)
    {
        g_mikupan_audio_revision = 1;
    }
}

float MikuPan_AudioGetMasterScale(void)
{
    return MikuPan_ClampFloat(mikupan_configuration.audio.master, 0.0f, 1.0f);
}

int MikuPan_AudioSurroundWanted(void)
{
#ifdef __PROSPERO__
    return mikupan_configuration.audio.surround != 0;
#else
    return 0;
#endif
}

/* 0 straight ahead of the camera, 1 straight behind, 0.5 beside it. */
static float SurroundRear(float rot)
{
    return 0.5f * (1.0f - cosf(rot));
}

void MikuPan_SurroundSeAngle(int slot, float rot)
{
    if (slot >= 0 && slot < 24)
    {
        MikuPan_VoiceSetRear(24 + slot, SurroundRear(rot));
    }
}

void MikuPan_SurroundSeUnplaced(int slot)
{
    if (slot >= 0 && slot < 24)
    {
        MikuPan_VoiceSetRear(24 + slot, 0.0f);
    }
}

/* The ADPCM channel 0 (SPU core 0 voices 0 and 1) carries the ghost voices,
 * the auto ghosts and the furniture sounds, each placed once a frame just
 * before its play or position command; anything else it plays is not. */
static float g_adpcm_rear_next;

void MikuPan_SurroundAdpcmAngle(float rot)
{
    g_adpcm_rear_next = SurroundRear(rot);
}

void MikuPan_SurroundAdpcmCommand(int channel)
{
    if (channel != 0)
    {
        return;
    }
    MikuPan_VoiceSetRear(0, g_adpcm_rear_next);
    MikuPan_VoiceSetRear(1, g_adpcm_rear_next);
    g_adpcm_rear_next = 0.0f;
}
