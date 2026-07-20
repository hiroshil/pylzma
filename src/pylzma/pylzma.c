/*
 * Python Bindings for LZMA
 *
 * Copyright (c) 2004-2010 by Joachim Bauch, mail@joachim-bauch.de
 * 7-Zip Copyright (C) 1999-2010 Igor Pavlov
 * LZMA SDK Copyright (C) 1999-2010 Igor Pavlov
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 * 
 * $Id$
 *
 */

#include <Python.h>

#include "../sdk/7zVersion.h"

#include "pylzma.h"
#include "pylzma_compress.h"
#include "pylzma_decompress.h"
#include "pylzma_decompressobj.h"
#if 0
#include "pylzma_compressobj.h"
#endif
#include "pylzma_compressfile.h"
#ifdef WITH_COMPAT
#include "pylzma_decompress_compat.h"
#include "pylzma_decompressobj_compat.h"
#endif

#if defined(WITH_THREAD) && !defined(PYLZMA_USE_GILSTATE)
PyInterpreterState* _pylzma_interpreterState = NULL;
#endif

PyMethodDef
methods[] = {
    // exported functions
    {"compress",      (PyCFunction)pylzma_compress,      METH_VARARGS | METH_KEYWORDS, (char *)&doc_compress},
    {"decompress",    (PyCFunction)pylzma_decompress,    METH_VARARGS | METH_KEYWORDS, (char *)&doc_decompress},
#ifdef WITH_COMPAT
    // compatibility functions
    {"decompress_compat",    (PyCFunction)pylzma_decompress_compat,    METH_VARARGS | METH_KEYWORDS, (char *)&doc_decompress_compat},
    {"decompressobj_compat", (PyCFunction)pylzma_decompressobj_compat, METH_VARARGS,                 (char *)&doc_decompressobj_compat},
#endif
    {NULL, NULL},
};

static void *Alloc(void *p, size_t size) { p = p; return malloc(size); }
static void Free(void *p, void *address) { p = p; free(address); }
ISzAlloc allocator = { Alloc, Free };

static int
pylzma_add_type(PyObject *module, const char *name, PyTypeObject *type)
{
    if (PyType_Ready(type) < 0)
        return -1;
    Py_INCREF(type);
    if (PyModule_AddObject(module, name, (PyObject *)type) < 0) {
        Py_DECREF(type);
        return -1;
    }
    return 0;
}

static PyObject *
pylzma_module_create(void)
{
    PyObject *m;

    CDecompressionObject_Type.tp_new = PyType_GenericNew;
    CCompressionFileObject_Type.tp_new = PyType_GenericNew;
#ifdef WITH_COMPAT
    CCompatDecompressionObject_Type.tp_new = PyType_GenericNew;
#endif

#if PY_MAJOR_VERSION >= 3
    static struct PyModuleDef moduledef = {
        PyModuleDef_HEAD_INIT,
        "pylzma",
        "Python bindings for LZMA SDK 4.65",
        -1,
        methods,
        NULL,
        NULL,
        NULL,
        NULL
    };
    m = PyModule_Create(&moduledef);
#else
    m = Py_InitModule("pylzma", methods);
#endif
    if (m == NULL)
        return NULL;

    if (pylzma_add_type(m, "decompressobj", &CDecompressionObject_Type) < 0)
        goto error;
    if (pylzma_add_type(m, "compressfile", &CCompressionFileObject_Type) < 0)
        goto error;
#ifdef WITH_COMPAT
    if (pylzma_add_type(m, "_decompressobj_compat_type", &CCompatDecompressionObject_Type) < 0)
        goto error;
#endif

    if (PyModule_AddIntConstant(m, "SDK_VER_MAJOR", MY_VER_MAJOR) < 0 ||
        PyModule_AddIntConstant(m, "SDK_VER_MINOR", MY_VER_MINOR) < 0 ||
        PyModule_AddIntConstant(m, "SDK_VER_BUILD", MY_VER_BUILD) < 0 ||
        PyModule_AddStringConstant(m, "SDK_VERSION", MY_VERSION) < 0 ||
        PyModule_AddStringConstant(m, "SDK_DATE", MY_DATE) < 0 ||
        PyModule_AddStringConstant(m, "SDK_COPYRIGHT", MY_COPYRIGHT) < 0 ||
        PyModule_AddStringConstant(m, "SDK_VERSION_COPYRIGHT_DATE", MY_VERSION_COPYRIGHT_DATE) < 0 ||
        PyModule_AddStringConstant(m, "ENCODER_SDK_VERSION", "4.65") < 0 ||
        PyModule_AddStringConstant(m, "ENCODER_SDK_DATE", "2009-02-03") < 0)
        goto error;

    return m;

error:
    Py_DECREF(m);
    return NULL;
}

#if PY_MAJOR_VERSION >= 3
PyMODINIT_FUNC
PyInit_pylzma(void)
{
    return pylzma_module_create();
}
#else
PyMODINIT_FUNC
initpylzma(void)
{
    (void)pylzma_module_create();
}
#endif
