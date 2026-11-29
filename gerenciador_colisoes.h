#ifndef _GERENCIADOR_COLISOES_
#define _GERENCIADOR_COLISOES_

#include "stdafx.h"

namespace TheLastKnights {

namespace Entidades {
class Projetil;
class Entidade;
class Chao;

namespace Obstaculos {
class Obstaculo;
}

namespace Personagens {
class Personagem;
class Inimigo;
class Jogador;
}

}

namespace Gerenciadores {

class Gerenciador_colisoes {

private:

    std::vector<Entidades::Personagens::Inimigo*> LIs;
    std::list<Entidades::Obstaculos::Obstaculo*> LOs;
    std::set<Entidades::Projetil*> LPs;

    Entidades::Personagens::Jogador* pJog1;
    Entidades::Personagens::Jogador* pJog2;
    Entidades::Chao* pChao;

    float larguraTela;
    float topoChao;
    float tempo;
    float tempoDano1;
    float tempoDano2;

    
    // Codigos do Monitor Vitor Colatusso
    void resolverColisaoCinematica(Entidades::Entidade* pJ,Entidades::Entidade* pE);
    bool verificarColisao(const Entidades::Entidade* pe1,const Entidades::Entidade* pe2) const;
    void colisoesChao(Entidades::Entidade* pe);
    void verificarLimites(Entidades::Personagens::Personagem* pP);
    void moverPos(Entidades::Entidade* pe,float dx, float dy);
    void tratarColisoesInimObstaculos();
    sf::FloatRect getLimites(const Entidades::Entidade* pE) const;

public:

    Gerenciador_colisoes(Entidades::Personagens::Jogador* pJ1 = nullptr,Entidades::Personagens::Jogador* pJ2 = nullptr);
    ~Gerenciador_colisoes();

    void incluirChao(Entidades::Chao* pC);
    void incluirInimigo(Entidades::Personagens::Inimigo* pI);
    void incluirObstaculo(Entidades::Obstaculos::Obstaculo* pO);
    void incluirProjetil(Entidades::Projetil* pP);

    void tratarColisoesChaoObstaculos();
    void tratarColisoesJogsObstaculos();
    void tratarColisoesJogsInimigos();
    void tratarColisoesJogsProjeteis();
    void tratarColisoesChaoPersonagens();

    void executar();

    void setJog1(Entidades::Personagens::Jogador* pJ);
    void setJog2(Entidades::Personagens::Jogador* pJ);

    void setLimites(float largura, float chao);
    void setTempo(float dt);

};

}

}

#endif
