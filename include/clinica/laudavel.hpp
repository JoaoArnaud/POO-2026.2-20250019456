#pragma once

#include <string>

namespace clinica {

class Laudavel {
public:
    virtual ~Laudavel() = default;

    virtual std::string laudo() const = 0;
    virtual int prazoLaudoDias() const = 0;
};

}  // namespace clinica
