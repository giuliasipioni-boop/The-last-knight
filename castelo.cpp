#include "castelo.h"
#include "rei.h"
#include "projetil.h"
#include "fogueira.h"
#include "stdafx.h"

namespace TheLastKnights {
namespace Fases {

using namespace Entidades;
using namespace Personagens;
using namespace Obstaculos;

Castelo::Castelo():
    Fase(), MaxReis(5), MaxFogueiras(5){

}

Castelo::~Castelo(){

}

void Castelo::inicializar(){
    criarCenario();
    criarInimigos();
    criarObstaculos();
}

void Castelo::criarInimigos(){
    criarEsqueletos();
    criarReis();
}

void Castelo::criarReis(){

    int quantidade = 3 + rand() % (MaxReis - 2);

    const float posicoes[5][2] = {
        {620.0, 450.0},
        {690.0, 30.0},
        {1180.0, 450.0},
        {490.0, 80.0},
        {850.0, 450.0},
    };

    for (int i = 0; i < quantidade; i++) {

        Rei* pR = new Rei(posicoes[i][0], posicoes[i][1]);
        pR->setEscala(0.4);
        pR->virar(false);
        pR->setJogadores(pJog1, pJog2);

        incluirGCInimigo(pR);
        adicionarEntidade(pR);
    }
}

void Castelo::criarProjeteis(){

    int tamanho = lista_ents.getTamanho();
    for (int i = 0; i < tamanho; i++) {

        Rei* pR = dynamic_cast<Rei*>(lista_ents[i]);
        if (pR != nullptr) {

            Projetil* pProj = pR->getProjetil();
            if (pProj != nullptr && !pProj->estaAssociado()) {
                pProj->setEscala(0.04);
                
                adicionarEntidade(pProj);
                incluirGCProjetil(pProj);
                
                pProj->setAsssociado(true);
            }
        }
    }
}

void Castelo::criarObstaculos(){
    criarPlataformas();
    criarFogueiras();
}

void Castelo::criarFogueiras(){
    
    int quantidade = 3 + rand() % (MaxFogueiras - 2);
    const float posicoes[5][2] = {
        {450.0, 550.0},
        {730.0, 550.0},
        {1000.0, 550.0},
        {580.0, 550.0},
        {1150.0, 550.0}
    };

    for (int i = 0; i < quantidade; i++) {

        Fogueira* pF = new Fogueira(posicoes[i][0], posicoes[i][1]);
        pF->setDanoso(true);
        pF->setEscala(0.25);

        incluirGCObstaculo(pF);
        adicionarEntidade(pF);
    }
}

void Castelo::executar(){

    lista_ents.executar();
    criarProjeteis();
    GC.executar();
}

}
}
