#include "VenvAction.hpp"
#include "venvDlgImpl.h"
#include "ManifestAction.hpp"

#include <wx/wxprec.h>
#ifndef WX_PRECOMP
  #include <wx/wx.h>
#endif

VenvAction::VenvAction(RegisterManifestCallback registerManifestCallback, RemoveManifestCallback removeManifestCallback)
  : sdm::plugin::ActionFeatureHelper("Plugin Manager", "Python"), m_registerManifestCallback(registerManifestCallback), m_removeManifestCallback(removeManifestCallback)
{
}

void VenvAction::execute() const
{
  wxInitialize();

  auto pDlg = new venvDlgImpl(nullptr, wxID_ANY, _("Python plugin management dialog"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);

  HWND hWx = static_cast<HWND>(pDlg->GetHandle());
  SetWindowLongPtr(hWx, GWLP_HWNDPARENT, static_cast<LONG_PTR>(m_hParentWnd));

  pDlg->setRegisterManifestCallback(m_registerManifestCallback);
  pDlg->setRemoveManifestCallback(m_removeManifestCallback);
  pDlg->Show();
}
