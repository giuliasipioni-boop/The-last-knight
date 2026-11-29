#ifndef _PRIMEIRAFASE_H_
#define _PRIMEIRAFASE_H_

#include "stdafx.h"
#include "fase.h"

namespace TheLastKnights {
namespace Fases {

class Masmorra : public Fase {

private:
    const int MaxMagos;
    const int MaxBarril;

protected:
    void criarInimigos();
    void criarObstaculos();

    void criarMagos();
    void criarBarril();

public:
    Masmorra();
    ~Masmorra();

    void inicializar();
    void executar();
};

}
}

#endif
