# QTI Gralloc (`sm8850`) for Mainline SM8250 (`kebab_mainline`)

This repository is a minimal mainline-adapted fork of LineageOS `hardware/qcom-caf/sm8850/display/hal` (`lineage-24.0-caf-sm8850`).

## What Is Used

Only **Gralloc** (`gralloc/`) and **QTI metadata** (`libqdmetadata/`) are built and shipped on `/vendor`:

- `vendor.qti.hardware.display.allocator-service` (AIDL Graphics Allocator)
- `mapper.qti.so` (IMapper 5)
- `libgrallocutils.so`, `libgralloccore.so`, `libgralloc.qti.so`, `libgralloctypes.so`
- `libqdMetaData.so`

All other subdirectories (`composer/`, `services/`, `liblight/`, `libdisplayconfig/`, `libhistogram/`, `dp_cec/`, `hdmi_cec/`, `gpu_tonemapper/`, `hwfence_client/`) are **not** built or installed; display composition is handled by `drm_hwcomposer-upstream` (`msm_dpu`) and GPU rendering by Mesa Turnip.

## Why `sm8850` Gralloc (Advantages)

1. **Mainline Linux 6.18 DMA-BUF heaps (no ION):** Legacy `sm8250` CAF gralloc depends on `/dev/ion`, which mainline Linux removed. `sm8850` gralloc uses modern DMA-BUF heaps (`system`, `system-uncached`).
2. **Android 17 IMapper 5 + AIDL Allocator:** Provides native `IMapper 5` (`mapper.qti`) and AIDL Allocator without legacy HIDL shims.
3. **Stock CamX compatibility:** Preserves QTI `private_handle_t` and `libqdMetaData.so`, allowing stock `camera.qcom.so` / CHI to share buffers directly with Mesa Turnip and SurfaceFlinger (not possible with generic `minigbm`/`gbm_mesa`).
4. **Full mainline SM8250 hardware media & GPU alignment:** Includes targeted fixes for:
   - **Zero-copy 8-bit UBWC 3.0 (`V4L2_PIX_FMT_QC08C` / `YCbCr_420_SP_VENUS_UBWC`):** 2-plane `DRM_FORMAT_MOD_QCOM_COMPRESSED` NV12 IMapper 5 `PLANE_LAYOUTS` for `msm_dpu` + Mesa Turnip, plus `qcom-venus` `get_framesize_raw_nv12_ubwc()` buffer sizing (480p–8K) while keeping 4-plane `QTI_YUV_PLANE_INFO` intact for CamX.
   - **Turnip RGB UBWC:** Auto-enabled `DRM_FORMAT_MOD_QCOM_COMPRESSED` for `RGBA_8888`/`RGBX_8888` and 64-byte Adreno linear alignment.
   - **10-bit HDR (`P010`), `YV12`, and CamX `NV21_ZSL`:** Correct DRM FourCCs, linear/plane ordering, and 128-byte stride alignment for upstream `qcom-venus` and Turnip.
   - **Memory safety & 32-bit builds:** Zero-initialized `private_handle_t`, guarded `munmap`/`lseek`/`MAP_FAILED` paths, and self-contained UAPI headers (`gralloc/include/`).
