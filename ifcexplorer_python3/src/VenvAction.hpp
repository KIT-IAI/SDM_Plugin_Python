#pragma once

#include "ActionFeatureHelper.hpp"
#include "AppFeatureHelper.hpp"
#include "PythonPluginManifest.hpp"

class PluginPython3;

class VenvAction : public sdm::plugin::ActionFeatureHelper
{
  public:
    VenvAction(RegisterManifestCallback registerManifestCallback, RemoveManifestCallback removeManifestCallback);

    void execute() const override;
    void setMainFrameWnd(intptr_t hParentWnd) { m_hParentWnd = hParentWnd; }

  private:
    intptr_t m_hParentWnd = 0;
    RegisterManifestCallback m_registerManifestCallback;
    RemoveManifestCallback m_removeManifestCallback;
};
