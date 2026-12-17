# OpenCV for PAM

Apache-2.0 OpenCV static libraries for every platform PAM ships on, built from source in CI and
published as GitHub Releases. PAM pins one release by URL and SHA256 and links OpenCV into its
own library, so no OpenCV file ships in a PAM package.

Each release contains a `pam-opencv-<version>-<platform>.tar.xz` per platform (headers, static
libraries, OpenCV's CMake package, `LICENSE`, `licenses/` with every 3rdparty notice,
`BUILDINFO.txt` with the exact CMake flags and `cv::getBuildInformation()`), the
`pam-opencv-<version>-source.tar.xz` every platform was built from, and `SHA256SUMS`.

## Using a release

Point `OpenCV_DIR` at the extracted platform directory's CMake package (`lib/cmake/opencv4` on
Linux, the directory root on Windows) and `find_package(OpenCV ...)`. On Windows also set
`OpenCV_STATIC=ON`: OpenCV's top-level Windows config otherwise looks for DLL builds and reports
no compatible binaries.

## Releasing

1. Edit `opencv.env` (upstream version, commit and SHA256, IPP ICV packages) or the build scripts.
2. Push a tag `opencv-<OPENCV_VERSION>-pam.<N>`; bump `N` for recipe-only changes.

The `Release` workflow builds, audits and publishes. Run it with `workflow_dispatch` to build and
audit without publishing.

## What is in the build

CMake flags live in `scripts/common_cmake.sh` plus a short platform list in each
`scripts/build_<platform>.sh`. Only the modules PAM uses, PNG and JPEG codecs, no video I/O
backend other than OpenCV's built-in image sequences and MJPEG, no plugin loading, no FFmpeg or
GStreamer, nothing detected from the build machine and nothing downloaded at configure time.
`scripts/audit_<platform>.sh` enforces this on every build.

## Patches

`scripts/make_source.sh` applies every `patches/*.patch` to the upstream tree, in name order,
before packing the source archive.

- `0001-armv7-fp64-gemm-simd-dispatch.patch`: upstream's own fix,
  [opencv/opencv#30152](https://github.com/opencv/opencv/pull/30152) (commit `5a30c27c98`, on
  `4.x` after 4.14.0, not in a release yet), unchanged. On targets with 128-bit SIMD but no
  64-bit float SIMD (ARMv7 NEON: `linux-cortexa9t2hf`, `android-armeabi-v7a`), OpenCV 4.14's `cv::gemm` on `CV_64F`
  matrices reads the doubles as floats and returns garbage or NaN. This breaks
  `estimateAffinePartial2D`'s Levenberg-Marquardt refine, among others. Drop this patch when the
  pin moves to an OpenCV release that includes it. The audit program checks `CV_64F` gemm
  against a known answer wherever it runs, including both ARMv7 targets under qemu-arm, so the
  bug cannot come back unnoticed.
