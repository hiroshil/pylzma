#!/usr/bin/env python3
from __future__ import annotations

import os
import sys
from pathlib import Path
from setuptools import Extension, setup

VERSION = "0.4.0+sdk465.1"

IS_WINDOWS = sys.platform == "win32"
libraries = ["user32", "oleaut32"] if IS_WINDOWS else []
compile_args = []
link_args = []
macros = [("PY_SSIZE_T_CLEAN", "1"), ("_7ZIP_ST", "1"), ("WITH_COMPAT", "1")]

if IS_WINDOWS:
    compile_args.append("/MT")

sources = [
    "src/pylzma/pylzma.c",
    "src/pylzma/pylzma_compress.c",
    "src/pylzma/pylzma_compressfile.c",
    "src/pylzma/pylzma_decompress.c",
    "src/pylzma/pylzma_decompressobj.c",
    "src/pylzma/pylzma_decompress_compat.c",
    "src/pylzma/pylzma_decompressobj_compat.c",
    "src/pylzma/pylzma_streams.c",
    "src/sdk/LzFind.c",
    "src/sdk/LzmaDec.c",
    "src/sdk/LzmaEnc.c",
    "src/compat/LzmaCompatDecode.c",
]

setup(
    name="pylzma",
    version=VERSION,
    description="Python bindings for LZMA SDK 4.65",
    long_description=(Path("readme.txt").read_text(encoding="latin-1") if Path("readme.txt").exists() else ""),
    author="Joachim Bauch",
    author_email="mail@joachim-bauch.de",
    license="LGPL-2.1-or-later",
    py_modules=["py7zlib"],
    ext_modules=[
        Extension(
            "pylzma",
            sources=sources,
            libraries=libraries,
            define_macros=macros,
            extra_compile_args=compile_args,
            extra_link_args=link_args,
        )
    ],
    python_requires=">=3.8",
    classifiers=[
        "Programming Language :: Python :: 3",
        "Programming Language :: Python :: 3 :: Only",
        "License :: OSI Approved :: GNU Lesser General Public License v2 or later (LGPLv2+)",
        "Operating System :: OS Independent",
    ],
    zip_safe=False,
)
