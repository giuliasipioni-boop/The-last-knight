#ifndef _JOGO_H_
#define _JOGO_H_

#include "stdafx.h"
#include "gerenciador_grafico.h"
#include "gerenciador_eventos.h"
#include "jogador.h"
#include "masmorra.h"
#include "castelo.h"
#include "menu.h"

namespace TheLastKnights {

class Jogo {
private:
    Gerenciadores::Gerenciador_grafico GG;
    Gerenciadores::Gerenciador_eventos* GE;

    Entidades::Personagens::Jogador* pJog1;
    Entidades::Personagens::Jogador* pJog2;

    Fases::Fase* pFaseAtual;
    int faseAtual;

    Menu menu;
    int nJog;

    sf::Clock relogio;

public:
    Jogo();
    ~Jogo();

    void executar();
    void setNJog(int nJog);
    void setFaseAtual(int fase);
    void salvar(float tempoTotal, float pontosTotal);
    bool carregarSave(float& tempoTotal, float& pontosTotal);
};

}

#endif
