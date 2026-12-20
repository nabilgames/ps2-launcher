/*
 * Lanceur PS2 : affiche une image (logo.png / logo.jpg convertie a la
 * compilation) pendant quelques secondes, puis lance cdrom0:\BOOT.01;1
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <gsKit.h>
#include <dmaKit.h>

/* ---- A MODIFIER SI BESOIN ---- */
#define CIBLE      "cdrom0:\\BOOT.01;1"
#define DUREE_SEC  4            /* duree d'affichage de l'image */
/* ------------------------------ */

#define IMG_W 640
#define IMG_H 448

extern const unsigned char logo_data[];   /* genere : IMG_W*IMG_H*3 octets RGB */

int main(int argc, char *argv[])
{
	GSGLOBAL *gs;
	GSTEXTURE tex;
	int i, frames, hz;
	unsigned char *buf;

	SifInitRpc(0);

	gs = gsKit_init_global();
	gs->PSM = GS_PSM_CT16;
	gs->PSMZ = GS_PSMZ_16S;
	gs->ZBuffering = GS_SETTING_OFF;
	gs->DoubleBuffering = GS_SETTING_OFF;
	gs->PrimAlphaEnable = GS_SETTING_OFF;
	gs->Dithering = GS_SETTING_OFF;

	dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC,
	            D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
	dmaKit_chan_init(DMA_CHANNEL_GIF);

	gsKit_vram_clear(gs);
	gsKit_init_screen(gs);
	gsKit_mode_switch(gs, GS_ONESHOT);
	gsKit_clear(gs, GS_SETREG_RGBAQ(0, 0, 0, 0x80, 0));

	/* copie de l'image dans un tampon aligne */
	buf = (unsigned char *)memalign(128, IMG_W * IMG_H * 3);
	if (buf != NULL) {
		memcpy(buf, logo_data, IMG_W * IMG_H * 3);

		memset(&tex, 0, sizeof(tex));
		tex.Width  = IMG_W;
		tex.Height = IMG_H;
		tex.PSM    = GS_PSM_CT24;
		tex.Mem    = (u32 *)buf;
		tex.Filter = GS_FILTER_LINEAR;
		tex.Vram   = gsKit_vram_alloc(gs, gsKit_texture_size(IMG_W, IMG_H, GS_PSM_CT24),
		                              GSKIT_ALLOC_USERBUFFER);
		gsKit_texture_upload(gs, &tex);

		gsKit_prim_sprite_texture(gs, &tex,
			0, 0, 0, 0,
			gs->Width, gs->Height, IMG_W, IMG_H,
			1, GS_SETREG_RGBAQ(0x80, 0x80, 0x80, 0x80, 0));
	}
	gsKit_queue_exec(gs);
	gsKit_sync_flip(gs);

	/* attente : 50 Hz en PAL, 60 Hz en NTSC */
	hz = (gs->Mode == GS_MODE_PAL) ? 50 : 60;
	frames = DUREE_SEC * hz;
	for (i = 0; i < frames; i++)
		gsKit_vsync_wait();

	gsKit_clear(gs, GS_SETREG_RGBAQ(0, 0, 0, 0x80, 0));
	gsKit_queue_exec(gs);
	gsKit_sync_flip(gs);

	LoadExecPS2(CIBLE, 0, NULL);
	SleepThread();
	return 0;
}
