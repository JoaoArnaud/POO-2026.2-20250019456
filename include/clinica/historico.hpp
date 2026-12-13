#pragma once

#include <memory>
#include <utility>
#include <vector>

#include "clinica/erros.hpp"

namespace clinica {

template <typename T>
class Historico : private std::vector<std::unique_ptr<T>> {
    using Registros = std::vector<std::unique_ptr<T>>;

public:
    using typename Registros::const_iterator;
    using Registros::size;
    using Registros::empty;
    using Registros::cbegin;
    using Registros::cend;

    const_iterator begin() const noexcept { return this->cbegin(); }
    const_iterator end() const noexcept { return this->cend(); }

    Historico& operator+=(std::unique_ptr<T> item) {
        if (!item) {
            throw ErroRegistroVazio();
        }
        this->push_back(std::move(item));
        return *this;
    }
};

}  // namespace clinica
