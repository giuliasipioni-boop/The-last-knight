#ifndef _CASTELO_H_
#define _CASTELO_H_

#include "stdafx.h"
#include "fase.h"

namespace TheLastKnights {

namespace Entidades {

    namespace Personagens {
        class Rei;
    }

    namespace Obstaculos {
        class Fogueira;
    }

    class Projetil;
}

namespace Fases {

class Castelo : public Fase {

private:
    const int MaxReis;

protected:
    void criarInimigos();
    void criarObstaculos();

    void criarReis();
    void criarProjeteis();
    void criarFogueiras();

    // Sobrecarga dos metodos
    Entidades::Personagens::Rei* criarReis(
        float x, float y, int vida);

    Entidades::Obstaculos::Fogueira* criarFogueiras(
        float x, float y, bool danoso);

    Entidades::Projetil* criarProjeteis(
        float x, float y, float velX, float velY,
        bool ativo);

public:
    Castelo();
    ~Castelo();

    void inicializar();
    void executar();

    bool carregarSalvo(std::istream& arquivo);
};

}
}

#endif
