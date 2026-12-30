#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>

namespace tiffany {

struct FieldInfo {
    std::string name;
    std::string type;
    uint32_t offset{};
};

struct MethodInfo {
    std::string name;
    uint32_t parameter_count{};
};

struct ClassInfo {
    std::string namesp;
    std::string name;

    std::vector<FieldInfo> fields;
    std::vector<MethodInfo> methods;
};

class Il2CppResolver {
public:
    bool load_metadata(const std::string& path);

    const ClassInfo* find_class(
        const std::string& namesp,
        const std::string& name
    ) const;

    const FieldInfo* find_field(
        const ClassInfo& klass,
        const std::string& name
    ) const;

    const MethodInfo* find_method(
        const ClassInfo& klass,
        const std::string& name
    ) const;

    bool loaded() const noexcept {
        return loaded_;
    }

private:
    bool loaded_{false};
    std::vector<ClassInfo> classes_;
};

}
