#include "GlobalPyState.h"
#include <Python.h>

void GlobalPyState::pyInitialize()
{
    Py_Initialize();
}

void GlobalPyState::pyShutDown()
{
    if (Py_IsInitialized())
    {
        PyGILState_STATE state = PyGILState_Ensure();

        PyGILState_Release(state);

        Py_FinalizeEx();
    }
}
