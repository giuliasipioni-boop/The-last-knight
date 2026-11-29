#include "masmorra.h"
#include "mago.h"
#include "barril.h"
#include "stdafx.h"

namespace TheLastKnights {
namespace Fases {

using namespace Entidades;
using namespace Personagens;
using namespace Obstaculos;

Masmorra::Masmorra(): Fase(), MaxMagos(6), MaxBarril(6){

}

Masmorra::~Masmorra(){

}

void Masmorra::inicializar(){
    criarCenario();
    criarInimigos();
    criarObstaculos();
}

void Masmorra::criarInimigos(){
    criarEsqueletos();
    criarMagos();
}

void Masmorra::criarMagos(){

    int quantidade = 3 + rand() % (MaxMagos - 2);
    const float posicoes[6][2] = {
        {620.0, 450.0},
        {690.0, 30.0},
        {1180.0, 450.0},
        {490.0, 80.0},
        {850.0, 450.0},
        {380.0, 450.0}
    };

    for (int i = 0; i < quantidade; i++) {

        Mago* pM = new Mago(posicoes[i][0], posicoes[i][1]);
        pM->setEscala(0.55);
        pM->virar(false);
        pM->setJogadores(pJog1, pJog2);

        incluirGCInimigo(pM);
        adicionarEntidade(pM);
    }
}

void Masmorra::criarObstaculos(){
    criarPlataformas();
    criarBarril();
}

void Masmorra::criarBarril(){

    int quantidade = 3 + rand() % (MaxBarril-2);
    const float posicoes[6][2] = {
        {430.0, 550.0},
        {750.0, 550.0},
        {1110.0, 550.0},
        {600.0, 550.0},
        {930.0, 550.0},
        {1050.0, 550.0}
    };

    for (int i = 0; i < quantidade; i++) {

        Barril* pB = new Barril(posicoes[i][0], posicoes[i][1]);
        pB->setDanoso(false);
        pB->setEscala(0.25);

        incluirGCObstaculo(pB);
        adicionarEntidade(pB);
    }
}

void Masmorra::executar(){
    
    lista_ents.executar();
    GC.executar();
}

}
}
