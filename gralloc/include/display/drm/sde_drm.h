/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
#ifndef _SDE_DRM_H_
#define _SDE_DRM_H_

#include <drm/drm_fourcc.h>

#ifndef DRM_FORMAT_MOD_QCOM_COMPRESSED
#define DRM_FORMAT_MOD_QCOM_COMPRESSED fourcc_mod_code(QCOM, 1)
#endif
#ifndef DRM_FORMAT_MOD_QCOM_DX
#define DRM_FORMAT_MOD_QCOM_DX         fourcc_mod_code(QCOM, 0x2)
#endif
#ifndef DRM_FORMAT_MOD_QCOM_TIGHT
#define DRM_FORMAT_MOD_QCOM_TIGHT      fourcc_mod_code(QCOM, 0x4)
#endif
#ifndef DRM_FORMAT_MOD_QCOM_TILE
#define DRM_FORMAT_MOD_QCOM_TILE       fourcc_mod_code(QCOM, 0x8)
#endif

#endif /* _SDE_DRM_H_ */
