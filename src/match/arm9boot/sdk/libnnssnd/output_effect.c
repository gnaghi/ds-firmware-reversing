/* nioufw: NitroSystem 2.2 (2005-11-15) source, copied for phase 1 matching. */
/* nioufw-include-local: ../include_nns */
/* nioufw-include: NitroSystem-2_2-051115/build/libraries/snd/src */
/*---------------------------------------------------------------------------*
  Project:  NitroSystem - Snd - libraries
  File:     output_effect.c

  Copyright 2004,2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: output_effect.c,v $
  Revision 1.6  06/28/2005 02:43:30  ida
  Fixed comments.

  Revision 1.5  04/27/2005 02:05:15  ida
  Optimized SurroundProc

  Revision 1.4  02/21/2005 02:37:17  ida
  Warning measures

  Revision 1.3  01/17/2005 02:54:16  ida
  Updated copyright year notation

  Revision 1.2  01/17/2005 01:26:23  ida
  added NNS_SndCaptureSetPostOutputEffectCallback

  Revision 1.1  10/04/2004 08:50:31  ida
  initial version

  Revision 1.5  09/15/2004 07:29:39  ida
  for SDK_SMALL_BUILD

  Revision 1.4  09/15/2004 04:53:40  ida
  change function interface

  Revision 1.3  08/19/2004 06:50:33  ida
  adjust decay

  Revision 1.2  08/04/2004 04:57:59  ida
  adjust decay ratio

  Revision 1.1  08/02/2004 05:32:24  ida
  initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nnsys/nioufw_nns.h>
#include <nnsys/snd/output_effect.h>

#include <nitro.h>
#include <nnsys/misc.h>
#include <nnsys/snd/capture.h>

/******************************************************************************
	macro definition
 ******************************************************************************/

#define SAMPLING_RATE  32000

#define SURROUND_MIX_DELAY       2
#define HEADEPHONE_MIX_DELAY    24
#define HEADEPHONE_SHIFT         2

#define DECAY_RATIO    0x3000

#define S16_MAX ((s16)0x7fff)
#define S16_MIN ((s16)-0x8000)

/******************************************************************************
	type definition
 ******************************************************************************/
struct CallbackInfo;

typedef void (*EffectFunc)(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    struct CallbackInfo* info
);

typedef struct CallbackInfo
{
    NNSSndCaptureOutputEffectType type;
    NNSSndCaptureCallback cbFunc;
    void* cbArg;
    union {
        s32 surround[ SURROUND_MIX_DELAY ];
        s32 headphone[ HEADEPHONE_MIX_DELAY ][2];
    } buffer;
} CallbackInfo;

/******************************************************************************
	static variable
 ******************************************************************************/

static CallbackInfo sCallbackInfo = {
    (NNSSndCaptureOutputEffectType)-1,
    NULL,
    NULL
};

/******************************************************************************
	static function declaration
 ******************************************************************************/
static void EffectCallback(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    NNSSndCaptureFormat format,
    void* arg
);
static void SurroundProc(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    CallbackInfo* info
);
static void NothingProc(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    CallbackInfo* info
);
#ifndef SDK_SMALL_BUILD
static void HeadphoneProc(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    CallbackInfo* info
);
static void MonoProc(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    CallbackInfo* info
);
#endif /* SDK_SMALL_BUILD*/

static s16 Cut_S32toS16( s32 val );

/******************************************************************************
	inline function
 ******************************************************************************/

static inline s16 Cut_S32toS16( s32 val )
{
    if ( val < S16_MIN ) val = S16_MIN;
    else if ( val > S16_MAX ) val = S16_MAX;
    return (s16)val;
}

/******************************************************************************
	public functions
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         NNS_SndCaptureStartOutputEffect

  Description:  start output effect

  Arguments:    buffer  - effect buffer address
                bufSize - effect buffer size in bytes
                type    - effect type

  Returns:      return TRUE if success
                return FALSE if fail
 *---------------------------------------------------------------------------*/
BOOL NNS_SndCaptureStartOutputEffect(    
    void* buffer,
    u32 bufSize,
    NNSSndCaptureOutputEffectType type
)
{
    NNS_ASSERTMSG( ( (u32)buffer & 0x1f ) == 0, "buffer address must be aligned to 32 bytes boundary." );
    NNS_ASSERTMSG( (     bufSize & 0x7f ) == 0, "buffer size must be aligned to 128 bytes boundary.");
    
    MI_CpuClear16( & sCallbackInfo.buffer, sizeof( sCallbackInfo.buffer ) );
    sCallbackInfo.type = type;
    
    if ( type == NNS_SND_CAPTURE_OUTPUT_EFFECT_SURROUND ) {
        SNDi_SetSurroundDecay( DECAY_RATIO );
    }
    
    return NNS_SndCaptureStartEffect(
        buffer,
        bufSize,
        NNS_SND_CAPTURE_FORMAT_PCM16,
        SAMPLING_RATE,
        2,
        EffectCallback,
        &sCallbackInfo
    );
}

/*---------------------------------------------------------------------------*
  Name:         NNS_SndCaptureStopOutputEffect

  Description:  stop surround

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NNS_SndCaptureStopOutputEffect( void )
{
    if ( sCallbackInfo.type == NNS_SND_CAPTURE_OUTPUT_EFFECT_SURROUND ) {
        SNDi_SetSurroundDecay( 0 );
    }
    
    NNS_SndCaptureStopEffect();
}


/*---------------------------------------------------------------------------*
  Name:         NNS_SndCaptureSetOutputEffectCallback

  Description:  set output effect callback function

  Arguments:    func - callback function.
                arg  - function argument

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NNS_SndCaptureSetOutputEffectCallback( NNSSndCaptureCallback func, void* arg )
{
    OSIntrMode enabled = OS_DisableInterrupts();;
    
    sCallbackInfo.cbFunc = func;
    sCallbackInfo.cbArg  = arg;

    (void)OS_RestoreInterrupts( enabled );
}


/******************************************************************************
	static function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         EffectCallback

  Description:  surround process

  Arguments:    bufferL_p - L buffer
                bufferR_p - R buffer
                len       - buffer length
                format    - sample format
                arg       - user data

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void EffectCallback(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    NNSSndCaptureFormat format,
    void* arg
)
{
    CallbackInfo* info = (CallbackInfo*)arg;

    if ( info->cbFunc != NULL ) {
        info->cbFunc( bufferL_p, bufferR_p, len, format, info->cbArg );
    }
    
    switch ( info->type ) {
    case NNS_SND_CAPTURE_OUTPUT_EFFECT_NORMAL:
        break;
    case NNS_SND_CAPTURE_OUTPUT_EFFECT_SURROUND:
        SurroundProc( bufferL_p, bufferR_p, len, info );
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         NothingProc

  Description:  This function performs no processes. 

  Arguments:    bufferL_p - L buffer
                bufferR_p - R buffer
                len       - buffer length
                info      - callback info

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void NothingProc(
    void* /*bufferL_p*/,
    void* /*bufferR_p*/,
    u32 /*len*/,
    CallbackInfo* /*info*/
)
{
    // do nothing
}

/*---------------------------------------------------------------------------*
  Name:         SurroundProc

  Description:  surround process

  Arguments:    bufferL_p - L buffer
                bufferR_p - R buffer
                len       - buffer length
                info      - callback info

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* nioufw: body before "Optimized SurroundProc" (rev 1.5): index loops, s32 history of the
   surround buffer, buffers flushed at the end, clamp tested with ">= S16_MAX + 1". The shifted
   indexes go through a temporary (`j`): written inline, CW folds the "- 2" into the load
   displacement, which the firmware does not (byte-exact, 2026-10-03). */
static inline s16 Cut_S32toS16_Old( s32 val )
{
    if ( val < S16_MIN ) val = S16_MIN;
    else if ( val >= S16_MAX + 1 ) val = S16_MAX;
    return (s16)val;
}

static void SurroundProc(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    CallbackInfo* info
)
{
    s16* lp = (s16*)bufferL_p;
    s16* rp = (s16*)bufferR_p;
    s16 org[ SURROUND_MIX_DELAY ];
    const unsigned long samples = len >> 1 ; // 16bit PCM
    long i;

    // store mix sample data
    for ( i = 0; i < SURROUND_MIX_DELAY; i++ ) {
        long j = (long)(i + samples - SURROUND_MIX_DELAY);
        org[i] = Cut_S32toS16_Old( lp[j] - rp[j] );
    }

    // Mixing
    for ( i = (long)samples - 1 ; i >= SURROUND_MIX_DELAY ; i-- )
    {
        long j = i - SURROUND_MIX_DELAY;
        s32 diff = lp[j] - rp[j];
        s32 temp;

        if ( diff >= 0 )
        {
            temp = lp[i] + diff;
            lp[i] = ( temp < S16_MAX + 1 ) ? (s16)temp : (s16)S16_MAX;
            temp = rp[i] - diff;
            rp[i] = ( temp >= S16_MIN ) ? (s16)temp : (s16)S16_MIN;
        }
        else
        {
            temp = lp[i] + diff;
            lp[i] = ( temp >= S16_MIN ) ? (s16)temp : (s16)S16_MIN;
            temp = rp[i] - diff;
            rp[i] = ( temp < S16_MAX + 1 ) ? (s16)temp : (s16)S16_MAX;
        }
    }

    for ( i = SURROUND_MIX_DELAY - 1 ; i >= 0 ; i-- )
    {
        lp[i] = Cut_S32toS16_Old( lp[i] + info->buffer.surround[i] );
        rp[i] = Cut_S32toS16_Old( rp[i] - info->buffer.surround[i] );
    }

    // store mix sample data
    for ( i = 0; i < SURROUND_MIX_DELAY; i++ ) {
        info->buffer.surround[i] = org[i];
    }

    DC_FlushRange( bufferL_p, len );
    DC_FlushRange( bufferR_p, len );
}

#ifndef SDK_SMALL_BUILD

/*---------------------------------------------------------------------------*
  Name:         HeadphoneProc

  Description:  headphone process

  Arguments:    bufferL_p - L buffer
                bufferR_p - R buffer
                len       - buffer length
                info      - callback info

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void HeadphoneProc(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    CallbackInfo* info
)
{
	s16* lp = (s16*)bufferL_p;
	s16* rp = (s16*)bufferR_p;
	const unsigned long samples = len >> 1 ; // 16bit PCM
	int i;
    s32 l;
    s32 r;
	int offset;
    unsigned long rest_samples;
    
    offset = 0;
    while ( samples > HEADEPHONE_MIX_DELAY + offset )
    {
        for ( i = 0 ; i < HEADEPHONE_MIX_DELAY ; i++ )
        {
            const register int x = i + offset;
            
            l = lp[ x ] + info->buffer.headphone[i][0];
            r = rp[ x ] + info->buffer.headphone[i][1];
            
            lp[ x ] = Cut_S32toS16( l );
            rp[ x ] = Cut_S32toS16( r );
            info->buffer.headphone[i][0] = ( r + 1 ) >> HEADEPHONE_SHIFT;
            info->buffer.headphone[i][1] = ( l + 1 ) >> HEADEPHONE_SHIFT;
        }
        offset += HEADEPHONE_MIX_DELAY;
    }
    
    rest_samples = samples - offset;
    for ( i = 0 ; i < rest_samples ; i++ ) {
        const int x = i + offset;
        
        l = lp[ x ] + info->buffer.headphone[i][0]; 
        r = rp[ x ] + info->buffer.headphone[i][1];
        lp[ x ] = Cut_S32toS16( l );
        rp[ x ] = Cut_S32toS16( r );
    }
    
    for ( i = 0 ; i < HEADEPHONE_MIX_DELAY - rest_samples ; i++ ) {
        info->buffer.headphone[i][0] = info->buffer.headphone[ i + rest_samples ][0];
        info->buffer.headphone[i][1] = info->buffer.headphone[ i + rest_samples ][1];
    }
    
    for ( i = 0 ; i < rest_samples ; i++ ) {
        const long x = (long)( i + HEADEPHONE_MIX_DELAY - rest_samples );
        
        info->buffer.headphone[ x ][0] = ( rp[ i + offset ] + 1 ) >> HEADEPHONE_SHIFT;
        info->buffer.headphone[ x ][1] = ( lp[ i + offset ] + 1 ) >> HEADEPHONE_SHIFT;
    }
}

/*---------------------------------------------------------------------------*
  Name:         MonoProc

  Description:  monoral process

  Arguments:    bufferL_p - L buffer
                bufferR_p - R buffer
                len       - buffer length
                info      - callback info

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void MonoProc(
    void* bufferL_p,
    void* bufferR_p,
    u32 len,
    CallbackInfo* /*info*/
)
{
	s16* lp = (s16*)bufferL_p;
	s16* rp = (s16*)bufferR_p;
	const unsigned long samples = len >> 1 ; // 16bit PCM
    register s32 x;
	int i;
    
    for ( i = 0 ; i < samples ; i++ )
    {
        x = lp[ i ];
        x += rp[ i ];
        x ++;
        x >>= 1;
        lp[ i ] = (s16)x;
    }
    MI_CpuCopyFast( bufferL_p, bufferR_p, len );    
}

#endif /* SDK_SMALL_BUILD*/

/*====== End of output_effect.c ======*/


