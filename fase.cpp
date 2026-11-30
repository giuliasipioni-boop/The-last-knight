#include "fase.h"
#include "chao.h"
#include "esqueleto.h"
#include "plataforma.h"
#include "personagem.h"
#include "inimigo.h"
#include "stdafx.h"

namespace TheLastKnights {
namespace Fases {

using namespace Entidades;
using namespace Personagens;
using namespace Obstaculos;

Fase::Fase():lista_ents(), GC(), MaxEsqueletos(7),MaxPlataformas(7) ,pontos(-1), totalInimigos(-1),pontuacao(-1.0), tempoTotal(0.0),pJog1(nullptr), pJog2(nullptr) {

    GC.setLimites(1280.0, 620.0);
}

Fase::~Fase(){
    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {
        delete lista_ents[i];
    }
    lista_ents.limpar();
}

void Fase::adicionarEntidade(Entidade* pE){
    if (pE != nullptr) {
        lista_ents.incluir(pE);
    }
}


void Fase::incluirGCInimigo(Inimigo* pI){
    if (pI != nullptr) {
        GC.incluirInimigo(pI);
    }
}

void Fase::incluirGCObstaculo(Obstaculo* pO){
    if (pO != nullptr) {
        GC.incluirObstaculo(pO);
    }
}

void Fase::incluirGCProjetil(Projetil* pP){
    if (pP != nullptr) {
        GC.incluirProjetil(pP);
    }
}

void Fase::incluirGCChao(Chao* pC){
    if (pC != nullptr) {
        GC.incluirChao(pC);
    }
}

void Fase::setJogadores(Jogador* jog1, Jogador* jog2){
    pJog1 = jog1;
    pJog2 = jog2;

    GC.setJog1(jog1);
    GC.setJog2(jog2);

    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {
        Inimigo* pI = dynamic_cast<Inimigo*>(lista_ents[i]);
        if (pI != nullptr) {
            pI->setJogadores(jog1, jog2);
        }
    }
}

void Fase::setTempo(float dt){

    GC.setTempo(dt);

    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {
        Entidade* pE = lista_ents[i];
        if (pE != nullptr) {
            pE->setTempo(dt);
        }
    }
}

void Fase::desenharEntidades(){

    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {
        Entidade* pE = lista_ents[i];
        if (pE != nullptr) {
            Personagem* pP =dynamic_cast<Personagem*>(pE);
            if (pP == nullptr || !pP->morto()) {
                pE->desenhar();
            }
        }
    }
}

void Fase::criarEsqueletos(){

    int quantidade = 3 + rand() % (MaxEsqueletos - 2);
    const float posicoes[7][2] = {
        {350.0, 500.0},
        {450.0, 180.0},
        {900.0, 500.0},
        {650.0, 80.0},
        {1100.0, 500.0},
        {550.0, 500.0},
        {780.0, 500.0}
    };

    for (int i = 0; i < quantidade; i++) {
        Esqueleto* pE = new Esqueleto(posicoes[i][0], posicoes[i][1]);

        pE->setEscala(0.8);
        pE->virar(false);

        incluirGCInimigo(pE);
        adicionarEntidade(pE);
    }
}

void Fase::criarPlataformas(){

    int quantidade = 3 + rand() % (MaxPlataformas - 2);

    const float posicoes[7][2] = {
        {200.0, 465.0},
        {420.0, 335.0},
        {630.0, 205.0},
        {840.0, 320.0},
        {1050.0, 375.0},
        {950.0, 180.0},
        {330.0, 120.0}
    };

    for (int i = 0; i < quantidade; i++) {

        Plataforma* pA = new Plataforma(posicoes[i][0], posicoes[i][1]);

        pA->setDanoso(false);

        incluirGCObstaculo(pA);
        adicionarEntidade(pA);
    }
}

void Fase::criarCenario(){

    Chao* pC = new Chao(0.0, 620.0, 1280.0, 100.0);

    incluirGCChao(pC);
    adicionarEntidade(pC);
}

void Fase::operator++(){
    pontos++;
}

void Fase::calcularPontos(float tempoTotal){

    pontos = 0;
    totalInimigos = 0;
    pontuacao = 0;

    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {
        Inimigo* pI =dynamic_cast<Inimigo*>(lista_ents[i]);
        
        if (pI != nullptr) {
            totalInimigos++;
            if (pI->morto()) {
                operator++();
            }
        }
    }

    if (totalInimigos > 0 && tempoTotal > 0) {
        
        pontuacao = (pontos * 1000.0) / (totalInimigos * tempoTotal);
        
        if (pJog2 != nullptr) {
            pontuacao /= 2;
        }
    }
}

float Fase::getPontos(){
    return pontuacao;
}

bool Fase::vitoria(){

    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {
        Inimigo* pI =dynamic_cast<Inimigo*>(lista_ents[i]);

        if (pI != nullptr && !pI->morto()) {
            return false;
        }
    }

    return true;
}

Listas::ListaEntidades* Fase::getListaEntidades(){

    return &lista_ents;
}

}
}
