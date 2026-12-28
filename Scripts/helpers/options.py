"""Supported, documented setup options. Arbitrary build-tool flags are rejected."""

from typing import TypedDict


class _SetupOptionRequired(TypedDict):
    name: str
    cache: str
    kind: str


# typing.NotRequired needs Python 3.11; Ubuntu 22.04 CI images ship 3.10, so
# the optional key lives in a total=False subclass instead.
class SetupOption(_SetupOptionRequired, total=False):
    choices: list[str]


OPTIONS: list[SetupOption] = [
    {"name": "shared", "cache": "BUILD_SHARED_LIBS", "kind": "bool"},
    {
        "name": "cuda-architectures",
        "cache": "CMAKE_CUDA_ARCHITECTURES",
        "kind": "string",
    },
    {"name": "cuda-compiler", "cache": "CMAKE_CUDA_COMPILER", "kind": "string"},
    {
        "name": "allow-unsupported-cuda-compiler",
        "cache": "CMAKE_CUDA_FLAGS",
        "kind": "cuda-compat",
    },
    {
        "name": "compile-commands",
        "cache": "CMAKE_EXPORT_COMPILE_COMMANDS",
        "kind": "bool",
    },
    {
        "name": "install-includedir",
        "cache": "CMAKE_INSTALL_INCLUDEDIR",
        "kind": "string",
    },
    {"name": "install-libdir", "cache": "CMAKE_INSTALL_LIBDIR", "kind": "string"},
    {"name": "prefix-path", "cache": "CMAKE_PREFIX_PATH", "kind": "string"},
    {"name": "cuda-toolkit-root", "cache": "CUDAToolkit_ROOT", "kind": "string"},
    {
        "name": "backend",
        "cache": "PROFILER_BACKEND",
        "kind": "upper-enum",
        "choices": ["KINETO", "ITT", "NONE"],
    },
    {
        "name": "cache-backend",
        "cache": "PROFILER_CACHE_BACKEND",
        "kind": "enum",
        "choices": ["none", "ccache", "sccache", "buildcache"],
    },
    {"name": "cxx-standard", "cache": "PROFILER_CXX_STANDARD", "kind": "string"},
    {"name": "benchmark", "cache": "PROFILER_ENABLE_BENCHMARKS", "kind": "bool"},
    {"name": "cache", "cache": "PROFILER_ENABLE_CACHE", "kind": "bool"},
    {"name": "clang-tidy", "cache": "PROFILER_ENABLE_CLANG_TIDY", "kind": "bool"},
    {"name": "coverage", "cache": "PROFILER_ENABLE_COVERAGE", "kind": "bool"},
    {"name": "examples", "cache": "PROFILER_ENABLE_EXAMPLES", "kind": "bool"},
    {"name": "icecc", "cache": "PROFILER_ENABLE_ICECC", "kind": "bool"},
    {"name": "install", "cache": "PROFILER_ENABLE_INSTALL", "kind": "bool"},
    {"name": "iwyu", "cache": "PROFILER_ENABLE_IWYU", "kind": "bool"},
    {"name": "libtorch", "cache": "PROFILER_ENABLE_LIBTORCH", "kind": "bool"},
    {"name": "testing", "cache": "PROFILER_ENABLE_TESTING", "kind": "bool"},
    {"name": "valgrind", "cache": "PROFILER_ENABLE_VALGRIND", "kind": "bool"},
    {
        "name": "gpu-backend",
        "cache": "PROFILER_GPU_BACKEND",
        "kind": "enum",
        "choices": ["none", "cuda", "hip", "metal"],
    },
    {"name": "require-cuda", "cache": "PROFILER_REQUIRE_CUDA", "kind": "bool"},
    {"name": "require-hip", "cache": "PROFILER_REQUIRE_HIP", "kind": "bool"},
    {"name": "require-nvtx", "cache": "PROFILER_REQUIRE_NVTX", "kind": "bool"},
    {"name": "sanitizer-types", "cache": "PROFILER_SANITIZER", "kind": "string"},
    {"name": "rocm-source-dir", "cache": "ROCM_SOURCE_DIR", "kind": "string"},
]
