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

Fase::Fase():
    lista_ents(), GC(), MaxEsqueletos(7),
    pontos(-1), totalInimigos(-1),
    pontuacao(-1.0), tempoTotal(0.0),
    pJog1(nullptr), pJog2(nullptr) {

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

void Fase::setJogadores(Jogador* jog1, Jogador* jog2){

    pJog1 = jog1;
    pJog2 = jog2;

    GC.setJog1(jog1);
    GC.setJog2(jog2);

    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {

        Inimigo* pI =
            dynamic_cast<Inimigo*>(lista_ents[i]);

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

            Personagem* pP =
                dynamic_cast<Personagem*>(pE);

            if (pP == nullptr || !pP->morto()) {
                pE->desenhar();
            }
        }
    }
}

// Cria esqueletos aleatoriamente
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

        criarEsqueletos(
            posicoes[i][0],
            posicoes[i][1], 1);
    }
}

// Cria plataformas aleatoriamente
void Fase::criarPlataformas(){

    int quantidade = 3 + rand() % 5;

    const float posicoes[7][2] = {

        {200.0, 465.0},
        {420.0, 335.0},
        {630.0, 205.0},
        {840.0, 320.0},
        {1050.0, 440.0},
        {950.0, 180.0},
        {330.0, 120.0}
    };

    for (int i = 0; i < quantidade; i++) {

        criarPlataformas(
            posicoes[i][0],
            posicoes[i][1], false);
    }
}

void Fase::criarCenario(){

    criarCenario(0.0, 620.0, 1280.0, 100.0);
}

void Fase::operator++(){

    pontos++;
}

void Fase::calcularPontos(float tempoTotal){

    pontos = 0;
    totalInimigos = 0;
    pontuacao = 0;

    for (size_t i = 0; i < lista_ents.getTamanho(); i++) {

        Inimigo* pI =
            dynamic_cast<Inimigo*>(lista_ents[i]);

        if (pI != nullptr) {

            totalInimigos++;

            if (pI->morto()) {
                operator++();
            }
        }
    }

    if (totalInimigos > 0 && tempoTotal > 0) {

        pontuacao = (pontos * 1000.0) /
                    (totalInimigos * tempoTotal);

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

        Inimigo* pI =
            dynamic_cast<Inimigo*>(lista_ents[i]);

        if (pI != nullptr && !pI->morto()) {
            return false;
        }
    }

    return true;
}

// Adaptado do codigo do Peteco
Listas::ListaEntidades* Fase::getListaEntidades(){

    return &lista_ents;
}

// Adaptado do codigo do monitor Stalingrado
Esqueleto* Fase::criarEsqueletos(
    float x, float y, int vida){

    Esqueleto* pE = new Esqueleto(x, y);

    pE->setVida(vida);
    pE->setEscala(0.8);
    pE->virar(false);

    GC.incluirInimigo(pE);
    adicionarEntidade(pE);

    return pE;
}

// Adaptado do codigo do monitor Stalingrado
Plataforma* Fase::criarPlataformas(
    float x, float y, bool danoso){

    Plataforma* pA = new Plataforma(x, y);

    pA->setDanoso(danoso);

    GC.incluirObstaculo(pA);
    adicionarEntidade(pA);

    return pA;
}

Chao* Fase::criarCenario(
    float x, float y, float largura, float altura){

    Chao* pC = new Chao(x, y, largura, altura);

    GC.incluirChao(pC);
    adicionarEntidade(pC);

    return pC;
}

// Recupera as entidades comuns as duas fases
bool Fase::carregarComum(std::istream& arquivo,
                         std::string classe,
                         float x, float y,
                         float velX, float velY,
                         bool noAr){

    if (classe == "Esqueleto") {

        int vida, direcao;

        if (!(arquivo >> vida >> direcao)) {
            return false;
        }
        
        Esqueleto* pE = criarEsqueletos(x, y, vida);

        pE->setDirecao(direcao);
        pE->setVelocidade(velX, velY);
        pE->setNoAr(noAr);
    }

    else if (classe == "Plataforma") {

        bool danoso;

        if (!(arquivo >> danoso)) {
            return false;
        }

        Plataforma* pA = criarPlataformas(x, y, danoso);

        pA->setVelocidade(velX, velY);
        pA->setNoAr(noAr);
    }

    else if (classe == "Chao") {

        float largura, altura;

        if (!(arquivo >> largura >> altura)) {
            return false;
        }

        criarCenario(x, y, largura, altura);
    }

    else {
        return false;
    }

    return true;
}

}
}
