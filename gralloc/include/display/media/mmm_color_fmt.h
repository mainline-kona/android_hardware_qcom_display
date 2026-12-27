/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
/*
 * SM8250 / mainline Venus-aligned MMM color format helpers for QTI Gralloc.
 * NV12 / NV21 linear alignment matches mainline qcom-venus (128x32).
 */
#ifndef __MMM_COLOR_FMT_H__
#define __MMM_COLOR_FMT_H__

#ifndef MMM_COLOR_FMT_ALIGN
#define MMM_COLOR_FMT_ALIGN(__sz, __align) (((__align) & ((__align) - 1)) ? \
	((((__sz) + (__align) - 1) / (__align)) * (__align)) : \
	(((__sz) + (__align) - 1) & (~((__align) - 1))))
#endif

#ifndef MMM_COLOR_FMT_ROUNDUP
#define MMM_COLOR_FMT_ROUNDUP(__sz, __r) (((__sz) + ((__r) - 1)) / (__r))
#endif

#define MMM_COLOR_FMT_NV12_STRIDE_ALIGN       128
#define MMM_COLOR_FMT_NV12_SCANLINE_ALIGN     32
#define MMM_COLOR_FMT_NV12_UV_SCANLINE_ALIGN  16

enum mmm_color_fmts {
	MMM_COLOR_FMT_NV12            = 0,
	MMM_COLOR_FMT_NV21            = 1,
	MMM_COLOR_FMT_NV12_UBWC       = 2,
	MMM_COLOR_FMT_NV12_BPP10_UBWC = 3,
	MMM_COLOR_FMT_RGBA8888        = 4,
	MMM_COLOR_FMT_RGBA8888_UBWC   = 5,
	MMM_COLOR_FMT_RGB565_UBWC     = 6,
	MMM_COLOR_FMT_P010_UBWC       = 7,
	MMM_COLOR_FMT_P010            = 8,
	MMM_COLOR_FMT_NV12_512        = 9,
	MMM_COLOR_FMT_P010_512        = 10,
	MMM_COLOR_FMT_RGBA1010102_UBWC = 11,
	MMM_COLOR_FMT_NV124R_UBWC     = 12,
	MMM_COLOR_FMT_P210            = 13,
	MMM_COLOR_FMT_P210_UBWC       = 14,
	MMM_COLOR_FMT_RGBA8888_L_2_1_UBWC = 15,
	MMM_COLOR_FMT_RGBA8888_L_8_5_UBWC = 16,
};

static inline unsigned int MMM_COLOR_FMT_Y_STRIDE(int color_fmt, int width)
{
	unsigned int alignment, stride = 0;

	if (width <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12:
	case MMM_COLOR_FMT_NV21:
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
		alignment = MMM_COLOR_FMT_NV12_STRIDE_ALIGN;
		stride = MMM_COLOR_FMT_ALIGN(width, alignment);
		break;
	case MMM_COLOR_FMT_NV12_512:
		alignment = 512;
		stride = MMM_COLOR_FMT_ALIGN(width, alignment);
		break;
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
		stride = MMM_COLOR_FMT_ALIGN(width, 192);
		stride = MMM_COLOR_FMT_ALIGN((stride * 4) / 3, 256);
		break;
	case MMM_COLOR_FMT_P010:
		/* Match mainline qcom-venus linear P010 stride (ALIGN(width * 2, 128)). */
		stride = MMM_COLOR_FMT_ALIGN(width * 2, 128);
		break;
	case MMM_COLOR_FMT_P010_UBWC:
	case MMM_COLOR_FMT_P210:
	case MMM_COLOR_FMT_P210_UBWC:
		stride = MMM_COLOR_FMT_ALIGN(width * 2, 256);
		break;
	case MMM_COLOR_FMT_P010_512:
		stride = MMM_COLOR_FMT_ALIGN(width * 2, 512);
		break;
	default:
		break;
	}
	return stride;
}

static inline unsigned int MMM_COLOR_FMT_UV_STRIDE(int color_fmt, int width)
{
	return MMM_COLOR_FMT_Y_STRIDE(color_fmt, width);
}

static inline unsigned int MMM_COLOR_FMT_Y_SCANLINES(int color_fmt, int height)
{
	unsigned int alignment, sclines = 0;

	if (height <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12:
	case MMM_COLOR_FMT_NV21:
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
	case MMM_COLOR_FMT_P010:
	case MMM_COLOR_FMT_P210:
		alignment = MMM_COLOR_FMT_NV12_SCANLINE_ALIGN;
		break;
	case MMM_COLOR_FMT_NV12_512:
	case MMM_COLOR_FMT_P010_512:
		alignment = 512;
		break;
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
	case MMM_COLOR_FMT_P010_UBWC:
	case MMM_COLOR_FMT_P210_UBWC:
		alignment = 16;
		break;
	default:
		return 0;
	}
	sclines = MMM_COLOR_FMT_ALIGN(height, alignment);
	return sclines;
}

static inline unsigned int MMM_COLOR_FMT_UV_SCANLINES(int color_fmt, int height)
{
	unsigned int alignment, sclines = 0;

	if (height <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12:
	case MMM_COLOR_FMT_NV21:
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
	case MMM_COLOR_FMT_P010:
	case MMM_COLOR_FMT_P010_UBWC:
		alignment = MMM_COLOR_FMT_NV12_UV_SCANLINE_ALIGN;
		sclines = MMM_COLOR_FMT_ALIGN((height + 1) >> 1, alignment);
		break;
	case MMM_COLOR_FMT_NV12_512:
	case MMM_COLOR_FMT_P010_512:
		alignment = 256;
		sclines = MMM_COLOR_FMT_ALIGN((height + 1) >> 1, alignment);
		break;
	case MMM_COLOR_FMT_P210:
	case MMM_COLOR_FMT_P210_UBWC:
		alignment = 32;
		sclines = MMM_COLOR_FMT_ALIGN(height, alignment);
		break;
	default:
		break;
	}
	return sclines;
}

static inline unsigned int MMM_COLOR_FMT_Y_META_STRIDE(int color_fmt, int width)
{
	int y_tile_width = 0, y_meta_stride = 0;

	if (width <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
	case MMM_COLOR_FMT_P010_UBWC:
	case MMM_COLOR_FMT_P210_UBWC:
		y_tile_width = 32;
		break;
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
		y_tile_width = 48;
		break;
	default:
		return 0;
	}
	y_meta_stride = MMM_COLOR_FMT_ROUNDUP(width, y_tile_width);
	y_meta_stride = MMM_COLOR_FMT_ALIGN(y_meta_stride, 64);
	return y_meta_stride;
}

static inline unsigned int MMM_COLOR_FMT_Y_META_SCANLINES(int color_fmt, int height)
{
	int y_tile_height = 0, y_meta_scanlines = 0;

	if (height <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
		y_tile_height = 8;
		break;
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
	case MMM_COLOR_FMT_P010_UBWC:
	case MMM_COLOR_FMT_P210_UBWC:
		y_tile_height = 4;
		break;
	default:
		return 0;
	}
	y_meta_scanlines = MMM_COLOR_FMT_ROUNDUP(height, y_tile_height);
	y_meta_scanlines = MMM_COLOR_FMT_ALIGN(y_meta_scanlines, 16);
	return y_meta_scanlines;
}

static inline unsigned int MMM_COLOR_FMT_UV_META_STRIDE(int color_fmt, int width)
{
	int uv_tile_width = 0, uv_meta_stride = 0;

	if (width <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
	case MMM_COLOR_FMT_P010_UBWC:
	case MMM_COLOR_FMT_P210_UBWC:
		uv_tile_width = 16;
		break;
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
		uv_tile_width = 24;
		break;
	default:
		return 0;
	}
	uv_meta_stride = MMM_COLOR_FMT_ROUNDUP((width + 1) >> 1, uv_tile_width);
	uv_meta_stride = MMM_COLOR_FMT_ALIGN(uv_meta_stride, 64);
	return uv_meta_stride;
}

static inline unsigned int MMM_COLOR_FMT_UV_META_SCANLINES(int color_fmt, int height)
{
	int uv_tile_height = 0, uv_meta_scanlines = 0;

	if (height <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
		uv_tile_height = 8;
		break;
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
	case MMM_COLOR_FMT_P010_UBWC:
	case MMM_COLOR_FMT_P210_UBWC:
		uv_tile_height = 4;
		break;
	default:
		return 0;
	}
	uv_meta_scanlines = MMM_COLOR_FMT_ROUNDUP((height + 1) >> 1, uv_tile_height);
	uv_meta_scanlines = MMM_COLOR_FMT_ALIGN(uv_meta_scanlines, 16);
	return uv_meta_scanlines;
}

static inline unsigned int MMM_COLOR_FMT_RGB_STRIDE(int color_fmt, int width)
{
	unsigned int alignment = 256, bpp = 4;

	if (width <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_RGBA8888:
	case MMM_COLOR_FMT_RGBA8888_UBWC:
	case MMM_COLOR_FMT_RGBA1010102_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_2_1_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_8_5_UBWC:
		bpp = 4;
		alignment = 256;
		break;
	case MMM_COLOR_FMT_RGB565_UBWC:
		bpp = 2;
		alignment = 256;
		break;
	default:
		return 0;
	}
	return MMM_COLOR_FMT_ALIGN(width * bpp, alignment);
}

static inline unsigned int MMM_COLOR_FMT_RGB_SCANLINES(int color_fmt, int height)
{
	unsigned int alignment = 16;

	if (height <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_RGBA8888:
		alignment = 32;
		break;
	case MMM_COLOR_FMT_RGBA8888_UBWC:
	case MMM_COLOR_FMT_RGBA1010102_UBWC:
	case MMM_COLOR_FMT_RGB565_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_2_1_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_8_5_UBWC:
		alignment = 16;
		break;
	default:
		return 0;
	}
	return MMM_COLOR_FMT_ALIGN(height, alignment);
}

static inline unsigned int MMM_COLOR_FMT_RGB_META_STRIDE(int color_fmt, int width)
{
	int rgb_tile_width = 16;
	int rgb_meta_stride = 0;

	if (width <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_RGBA8888_UBWC:
	case MMM_COLOR_FMT_RGBA1010102_UBWC:
	case MMM_COLOR_FMT_RGB565_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_2_1_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_8_5_UBWC:
		rgb_tile_width = 16;
		break;
	default:
		return 0;
	}
	rgb_meta_stride = MMM_COLOR_FMT_ROUNDUP(width, rgb_tile_width);
	rgb_meta_stride = MMM_COLOR_FMT_ALIGN(rgb_meta_stride, 64);
	return rgb_meta_stride;
}

static inline unsigned int MMM_COLOR_FMT_RGB_META_SCANLINES(int color_fmt, int height)
{
	int rgb_tile_height = 4;
	int rgb_meta_scanlines = 0;

	if (height <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_RGBA8888_UBWC:
	case MMM_COLOR_FMT_RGBA1010102_UBWC:
	case MMM_COLOR_FMT_RGB565_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_2_1_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_8_5_UBWC:
		rgb_tile_height = 4;
		break;
	default:
		return 0;
	}
	rgb_meta_scanlines = MMM_COLOR_FMT_ROUNDUP(height, rgb_tile_height);
	rgb_meta_scanlines = MMM_COLOR_FMT_ALIGN(rgb_meta_scanlines, 16);
	return rgb_meta_scanlines;
}

static inline unsigned int MMM_COLOR_FMT_BUFFER_SIZE(int color_fmt, int width, int height)
{
	unsigned int size = 0;
	unsigned int uv_alignment = 4096;
	unsigned int y_plane, uv_plane, y_stride, uv_stride, y_sclines, uv_sclines;
	unsigned int y_meta_stride, y_meta_scanlines, y_meta_plane;
	unsigned int uv_meta_stride, uv_meta_scanlines, uv_meta_plane;
	unsigned int rgb_stride, rgb_scanlines, rgb_plane;
	unsigned int rgb_meta_stride, rgb_meta_scanlines, rgb_meta_plane;

	if (width <= 0 || height <= 0)
		return 0;

	switch (color_fmt) {
	case MMM_COLOR_FMT_NV12:
	case MMM_COLOR_FMT_NV21:
	case MMM_COLOR_FMT_NV12_512:
	case MMM_COLOR_FMT_P010:
	case MMM_COLOR_FMT_P010_512:
	case MMM_COLOR_FMT_P210:
		y_stride = MMM_COLOR_FMT_Y_STRIDE(color_fmt, width);
		y_sclines = MMM_COLOR_FMT_Y_SCANLINES(color_fmt, height);
		uv_stride = MMM_COLOR_FMT_UV_STRIDE(color_fmt, width);
		uv_sclines = MMM_COLOR_FMT_UV_SCANLINES(color_fmt, height);
		y_plane = y_stride * y_sclines;
		uv_plane = uv_stride * uv_sclines;
		size = MMM_COLOR_FMT_ALIGN(y_plane + uv_plane, 4096);
		break;
	case MMM_COLOR_FMT_NV12_UBWC:
	case MMM_COLOR_FMT_NV124R_UBWC:
	case MMM_COLOR_FMT_NV12_BPP10_UBWC:
	case MMM_COLOR_FMT_P010_UBWC:
	case MMM_COLOR_FMT_P210_UBWC:
		y_stride = MMM_COLOR_FMT_Y_STRIDE(color_fmt, width);
		y_sclines = MMM_COLOR_FMT_Y_SCANLINES(color_fmt, height);
		y_plane = MMM_COLOR_FMT_ALIGN(y_stride * y_sclines, uv_alignment);
		uv_stride = MMM_COLOR_FMT_UV_STRIDE(color_fmt, width);
		uv_sclines = MMM_COLOR_FMT_UV_SCANLINES(color_fmt, height);
		uv_plane = MMM_COLOR_FMT_ALIGN(uv_stride * uv_sclines, uv_alignment);
		y_meta_stride = MMM_COLOR_FMT_Y_META_STRIDE(color_fmt, width);
		y_meta_scanlines = MMM_COLOR_FMT_Y_META_SCANLINES(color_fmt, height);
		y_meta_plane = MMM_COLOR_FMT_ALIGN(y_meta_stride * y_meta_scanlines, uv_alignment);
		uv_meta_stride = MMM_COLOR_FMT_UV_META_STRIDE(color_fmt, width);
		uv_meta_scanlines = MMM_COLOR_FMT_UV_META_SCANLINES(color_fmt, height);
		uv_meta_plane = MMM_COLOR_FMT_ALIGN(uv_meta_stride * uv_meta_scanlines, uv_alignment);
		size = MMM_COLOR_FMT_ALIGN(y_plane + uv_plane + y_meta_plane + uv_meta_plane, 4096);
		break;
	case MMM_COLOR_FMT_RGBA8888:
		rgb_stride = MMM_COLOR_FMT_RGB_STRIDE(color_fmt, width);
		rgb_scanlines = MMM_COLOR_FMT_RGB_SCANLINES(color_fmt, height);
		size = MMM_COLOR_FMT_ALIGN(rgb_stride * rgb_scanlines, 4096);
		break;
	case MMM_COLOR_FMT_RGBA8888_UBWC:
	case MMM_COLOR_FMT_RGBA1010102_UBWC:
	case MMM_COLOR_FMT_RGB565_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_2_1_UBWC:
	case MMM_COLOR_FMT_RGBA8888_L_8_5_UBWC:
		rgb_stride = MMM_COLOR_FMT_RGB_STRIDE(color_fmt, width);
		rgb_scanlines = MMM_COLOR_FMT_RGB_SCANLINES(color_fmt, height);
		rgb_plane = MMM_COLOR_FMT_ALIGN(rgb_stride * rgb_scanlines, uv_alignment);
		rgb_meta_stride = MMM_COLOR_FMT_RGB_META_STRIDE(color_fmt, width);
		rgb_meta_scanlines = MMM_COLOR_FMT_RGB_META_SCANLINES(color_fmt, height);
		rgb_meta_plane = MMM_COLOR_FMT_ALIGN(rgb_meta_stride * rgb_meta_scanlines, uv_alignment);
		size = MMM_COLOR_FMT_ALIGN(rgb_plane + rgb_meta_plane, 4096);
		break;
	default:
		break;
	}
	return size;
}

#endif /* __MMM_COLOR_FMT_H__ */
