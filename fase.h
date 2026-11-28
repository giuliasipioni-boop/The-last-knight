#ifndef _FASE_H_
#define _FASE_H_

#include "stdafx.h"
#include "ente.h"
#include "listaEntidades.h"
#include "gerenciador_colisoes.h"
#include <fstream>
#include <string>

namespace TheLastKnights {

namespace Entidades {

    namespace Personagens {
        class Esqueleto;
    }

    namespace Obstaculos {
        class Plataforma;
    }

    class Chao;
}

namespace Fases {

class Fase : public Ente {

protected:
    Listas::ListaEntidades lista_ents;
    Gerenciadores::Gerenciador_colisoes GC;

    const int MaxEsqueletos;
    int pontos;
    int totalInimigos;
    float pontuacao;
    float tempoTotal;

    Entidades::Personagens::Jogador* pJog1;
    Entidades::Personagens::Jogador* pJog2;

    void criarEsqueletos();
    void criarPlataformas();
    void criarCenario();

    void adicionarEntidade(Entidades::Entidade* pE);

    virtual void criarInimigos() = 0;
    virtual void criarObstaculos() = 0;

    // Sobrecarga dos metodos de criacao
    Entidades::Personagens::Esqueleto* criarEsqueletos(
        float x, float y, int vida);

    Entidades::Obstaculos::Plataforma* criarPlataformas(
        float x, float y, bool danoso);

    Entidades::Chao* criarCenario(
        float x, float y, float largura, float altura);

    bool carregarComum(std::istream& arquivo,
                       std::string classe,
                       float x, float y,
                       float velX, float velY,
                       bool noAr);

public:
    Fase();
    virtual ~Fase();

    void setJogadores(
        Entidades::Personagens::Jogador* jog1,
        Entidades::Personagens::Jogador* jog2);

    void setTempo(float dt);
    void desenharEntidades();

    void operator++();
    void calcularPontos(float tempoTotal);
    float getPontos();
    bool vitoria();

    Listas::ListaEntidades* getListaEntidades();

    virtual void inicializar() = 0;
    virtual void executar() = 0;

    virtual bool carregarSalvo(std::istream& arquivo) = 0;
};

}
}

#endif
