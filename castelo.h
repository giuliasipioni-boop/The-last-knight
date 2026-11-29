#ifndef _CASTELO_H_
#define _CASTELO_H_

#include "stdafx.h"
#include "fase.h"

namespace TheLastKnights {
namespace Fases {

class Castelo : public Fase {

private:
    const int MaxReis;
    const int MaxFogueiras;

protected:
    void criarInimigos();
    void criarObstaculos();

    void criarReis();
    void criarProjeteis();
    void criarFogueiras();

public:
    Castelo();
    ~Castelo();

    void inicializar();
    void executar();
};

}
}

#endif
