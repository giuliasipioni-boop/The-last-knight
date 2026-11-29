#ifndef _FASE_H_
#define _FASE_H_

#include "stdafx.h"
#include "ente.h"
#include "listaEntidades.h"
#include "gerenciador_colisoes.h"

namespace TheLastKnights {

namespace Entidades {

namespace Personagens {
class Jogador;
class Inimigo;
}

namespace Obstaculos {
class Obstaculo;
}

class Chao;
class Projetil;

}

namespace Fases {

class Fase : public Ente {

protected:
    Listas::ListaEntidades lista_ents;
    Gerenciadores::Gerenciador_colisoes GC;

    const int MaxEsqueletos;
    const int MaxPlataformas;
    int pontos;
    int totalInimigos;
    float pontuacao;
    float tempoTotal;

    Entidades::Personagens::Jogador* pJog1;
    Entidades::Personagens::Jogador* pJog2;

    void criarEsqueletos();
    void criarPlataformas();
    void criarCenario();

    virtual void criarInimigos() = 0;
    virtual void criarObstaculos() = 0;

public:
    Fase();
    virtual ~Fase();

    void setJogadores(Entidades::Personagens::Jogador* jog1, Entidades::Personagens::Jogador* jog2);

    void setTempo(float dt);
    void desenharEntidades();

    void operator++();
    void calcularPontos(float tempoTotal);
    float getPontos();
    bool vitoria();

    Listas::ListaEntidades* getListaEntidades();
    void adicionarEntidade(Entidades::Entidade* pE);

    void incluirGCInimigo(Entidades::Personagens::Inimigo* pI);
    void incluirGCObstaculo(Entidades::Obstaculos::Obstaculo* pO);
    void incluirGCProjetil(Entidades::Projetil* pP);
    void incluirGCChao(Entidades::Chao* pC);

    virtual void inicializar() = 0;
    virtual void executar() = 0;
};

}
}

#endif
