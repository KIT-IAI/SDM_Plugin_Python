#include <python.h>
#include "IfcDBState.hpp"

void initPopulationObserver(PyObject* module);

class PyPopulationObserver : public IfcDB::utils::PopulationObserver
{
  public:
    using IfcDB::utils::PopulationObserver::PopulationObserver;

    void selectEntity(IfcDB::ifcOid oid, bool selected) override;

    void setState(IfcDBState* state)
    {
      if (state)
      {
        m_pState = state;
      }
    }

  private:
    IfcDBState* m_pState = nullptr;
};
