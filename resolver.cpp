#include "resolver.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

namespace tiffany {

bool Il2CppResolver::load_metadata(
    const std::string& path
) {
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open())
        return false;

    std::vector<char> data(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );

    if (data.size() < 8)
        return false;

    classes_.clear();
    loaded_ = false;

    // Metadata parsing is format-version dependent.
    // Header and table validation belongs here.

    return false;
}

const ClassInfo* Il2CppResolver::find_class(
    const std::string& namesp,
    const std::string& name
) const {
    for (const auto& klass : classes_) {
        if (klass.namesp == namesp &&
            klass.name == name) {
            return &klass;
        }
    }

    return nullptr;
}

const FieldInfo* Il2CppResolver::find_field(
    const ClassInfo& klass,
    const std::string& name
) const {
    for (const auto& field : klass.fields) {
        if (field.name == name)
            return &field;
    }

    return nullptr;
}

const MethodInfo* Il2CppResolver::find_method(
    const ClassInfo& klass,
    const std::string& name
) const {
    for (const auto& method : klass.methods) {
        if (method.name == name)
            return &method;
    }

    return nullptr;
}

}
