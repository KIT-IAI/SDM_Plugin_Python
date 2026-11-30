#pragma once

struct GlobalPyState
{
    void pyInitialize();
    void pyShutDown();

    bool pyInitialized = false;
};
