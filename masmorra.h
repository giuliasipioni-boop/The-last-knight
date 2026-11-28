#ifndef _PRIMEIRAFASE_H_
#define _PRIMEIRAFASE_H_

#include "stdafx.h"
#include "fase.h"

namespace TheLastKnights {

namespace Entidades {

    namespace Personagens {
        class Mago;
    }

    namespace Obstaculos {
        class Barril;
    }
}

namespace Fases {

class Masmorra : public Fase {

private:
    const int MaxMagos;

protected:
    void criarInimigos();
    void criarObstaculos();

    void criarMagos();
    void criarBarril();

    // Sobrecarga dos metodos
    Entidades::Personagens::Mago* criarMagos(
        float x, float y, int vida);

    Entidades::Obstaculos::Barril* criarBarril(
        float x, float y, bool danoso);

public:
    Masmorra();
    ~Masmorra();

    void inicializar();
    void executar();

    bool carregarSalvo(std::istream& arquivo);
};

}
}

#endif

