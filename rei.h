#ifndef REI_H
#define REI_H

#include "inimigo.h"
#include "jogador.h"
#include "projetil.h"

namespace TheLastKnights {
namespace Entidades {
namespace Personagens {

class Jogador;

class Rei : public Inimigo {
private:
    int direcao;
    bool lancouProjetil;
    Projetil* pProj;
    float tempoLancamento;

public:
    //construtora e destrutora
    Rei(float x, float y);
    virtual ~Rei();

    void mover();
    void inverterDirecao();
    void setDirecao(int direcao);

    void setProjetil(Projetil* p);
    Projetil* getProjetil();
    void lancarProjetil();
    void setLancouProjetil(bool lancouProjetil);
    void setTempoLancamento(float tempoLancamento);
    
    
    void executar();
    void danificar(Jogador* pJog);
    void salvar(std::ostream& arquivo);
};

}
}
}

#endif



