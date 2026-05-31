#pragma once
// ============================================================
//  NakeEngine — PythonBridge.h
//  Intègre Python 3 via pybind11 pour scripter les jeux
// ============================================================
#include <string>

namespace Nake {

class PythonBridge {
public:
    static PythonBridge& get();

    // Lance l'interpréteur + importe le script Python du jeu
    bool init(const std::string& main_script);
    void shutdown();

    // Appelés chaque frame par Engine
    void call_update(float dt);
    void call_draw();

    // Appel générique Python depuis C++
    void call_function(const std::string& func_name);
    void call_function(const std::string& func_name, float arg);

    // Expose l'API Nake à Python (appelé dans init)
    void register_api();

    bool is_ready() const { return m_ready; }

private:
    PythonBridge() = default;
    bool        m_ready = false;
    std::string m_script;
    void*       m_module   = nullptr;   // PyObject* module
    void*       m_fn_update = nullptr;
    void*       m_fn_draw   = nullptr;
};

} // namespace Nake
