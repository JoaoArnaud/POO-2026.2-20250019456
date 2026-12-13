#include "clinica/servicos.hpp"

#include <cstddef>
#include <utility>

#include "clinica/erros.hpp"
#include "clinica/laudavel.hpp"

namespace clinica {

ResultadoDoPedido pedirExame(const std::string& data, const std::string& nome,
                             const std::string& preco, const std::string& responsavel) {
    const std::string digitos = "0123456789";

    if (data.size() != 10 || data[2] != '/' || data[5] != '/' ||
        (data.substr(0, 2) + data.substr(3, 2) + data.substr(6)).find_first_not_of(digitos) !=
            std::string::npos) {
        return Recusa{Motivo::DataInvalida, data};
    }
    const int dia = std::stoi(data.substr(0, 2));
    const int mes = std::stoi(data.substr(3, 2));
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12) {
        return Recusa{Motivo::DataInvalida, data};
    }

    if (nome.find_first_not_of(' ') == std::string::npos) {
        return Recusa{Motivo::NomeVazio, nome};
    }

    // ate R$ 99.999,99 por exame, para a soma do prontuario caber num int
    const std::size_t virgula = preco.find_first_of(",.");
    const std::string reais = preco.substr(0, virgula);
    const std::string centavos = virgula == std::string::npos ? "" : preco.substr(virgula + 1);
    if (reais.empty() || reais.size() > 5 || centavos.size() > 2 ||
        (virgula != std::string::npos && centavos.empty()) ||
        (reais + centavos).find_first_not_of(digitos) != std::string::npos) {
        return Recusa{Motivo::PrecoInvalido, preco};
    }
    int valor = std::stoi(reais) * 100;
    if (!centavos.empty()) {
        valor += std::stoi(centavos) * (centavos.size() == 1 ? 10 : 1);
    }
    if (valor == 0) {
        return Recusa{Motivo::PrecoZerado, preco};
    }

    return std::make_unique<Exame>(data, responsavel, nome, valor);
}

void registrarPedido(Prontuario& prontuario, ResultadoDoPedido pedido,
                     VisaoDoProntuario& visao) {
    if (const auto* recusa = std::get_if<Recusa>(&pedido)) {
        visao.mostrarRecusa(*recusa);
        return;
    }
    prontuario += std::move(std::get<std::unique_ptr<Exame>>(pedido));
    visao.mostrarProntuario(prontuario);
}

std::string emitirLaudo(const Atendimento& atendimento) {
    const auto* laudavel = dynamic_cast<const Laudavel*>(&atendimento);
    if (laudavel == nullptr) {
        throw ErroSemLaudo(atendimento.descricao());
    }
    return laudavel->laudo() + " (prazo: " + std::to_string(laudavel->prazoLaudoDias()) +
           " dia(s))";
}

}  // namespace clinica
