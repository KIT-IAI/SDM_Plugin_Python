#include "PopulationObserverBinding.h"
#include "IfcDBState.hpp"
#include "InterpreterError.hpp"

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <ifcdb/utils/PopulationObserver.hpp>

namespace py = pybind11;

extern IfcDBState& getIfcDBState();

void PyPopulationObserver::selectEntity(IfcDB::ifcOid oid, bool selected)
{
  py::gil_scoped_acquire gil;

  try
  {
    py::function override = py::get_override(static_cast<const PyPopulationObserver*>(this), "select_entity");

    if (override)
    {
      override(oid, selected);
    }
  }
  catch (const py::error_already_set& e)
  {
    py::object type = e.type();
    py::object value = e.value();

    std::string errorType = type.attr("__name__").cast<std::string>();
    std::string shortMessage = py::str(value).cast<std::string>();
    std::string longMessage = e.what();
    std::string file;

    throw InterpreterError(errorType, shortMessage, longMessage, file);
  }
  catch (const std::exception& e)
  {
    std::stringstream message;
    message << "C++ Exception in select_entity: " << e.what() << std::endl;

    throw std::runtime_error(message.str());
  }
  catch (...)
  {
    throw std::runtime_error("Unknown exception in select_entity");
  }
}

void initPopulationObserver(PyObject* module)
{
    py::module_ m = py::reinterpret_borrow<py::module_>(module);

    if (!py::hasattr(m, "PopulationObserver"))
    {
        py::class_<IfcDB::utils::PopulationObserver, std::shared_ptr<IfcDB::utils::PopulationObserver>>(m, "PopulationObserverBase");
        py::class_<PyPopulationObserver, IfcDB::utils::PopulationObserver, std::shared_ptr<PyPopulationObserver>>(m, "PopulationObserver").def(py::init<>());
    }

    m.def("register_population_observer", [](std::shared_ptr<PyPopulationObserver> observer)
    {
        auto& state = getIfcDBState();
        observer->setState(&state);

        if (state.db)
        {
            state.db->getMessageLogger()->addMessage(new IfcDB::Message(IfcDB::MT_DEBUG, L"PythonMessage", L"Observer registered"));
        }

        state.states->subscribe(*observer);
    });

    m.def("unregister_population_observer", [](std::shared_ptr<PyPopulationObserver> observer)
    {
        auto& state = getIfcDBState();

        state.states->unsubscribe(*observer);
    });
}