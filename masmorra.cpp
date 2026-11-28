#include "masmorra.h"
#include "mago.h"
#include "barril.h"
#include "stdafx.h"

namespace TheLastKnights {
namespace Fases {

using namespace Entidades;
using namespace Personagens;
using namespace Obstaculos;

Masmorra::Masmorra(): Fase(), MaxMagos(6){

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

        criarMagos(
            posicoes[i][0],
            posicoes[i][1], 2);
    }
}

void Masmorra::criarObstaculos(){

    criarPlataformas();
    criarBarril();
}

void Masmorra::criarBarril(){

    int quantidade = 3 + rand() % 3;

    const float posicoes[5][2] = {

        {430.0, 550.0},
        {750.0, 550.0},
        {1110.0, 550.0},
        {600.0, 550.0},
        {930.0, 550.0}
    };

    for (int i = 0; i < quantidade; i++) {

        criarBarril(
            posicoes[i][0],
            posicoes[i][1], false);
    }
}

void Masmorra::executar(){

    lista_ents.executar();
    GC.executar();
}

// Adaptado do codigo do monitor Stalingrado
Mago* Masmorra::criarMagos(
    float x, float y, int vida){

    Mago* pM = new Mago(x, y);

    pM->setVida(vida);
    pM->setEscala(0.55);
    pM->virar(false);
    pM->setJogadores(pJog1, pJog2);

    GC.incluirInimigo(pM);
    adicionarEntidade(pM);

    return pM;
}

// Adaptado do codigo do monitor Stalingrado
Barril* Masmorra::criarBarril(
    float x, float y, bool danoso){

    Barril* pB = new Barril(x, y);

    pB->setDanoso(danoso);
    pB->setEscala(0.25);

    GC.incluirObstaculo(pB);
    adicionarEntidade(pB);

    return pB;
}

// Adaptado do codigo do monitor Stalingrado
bool Masmorra::carregarSalvo(std::istream& arquivo){

    int id;
    std::string classe;

    float x, y, velX, velY;
    bool noAr;

    while (arquivo >> id >> classe) {

        if (!(arquivo >> x >> y >> velX >> velY >> noAr)) {
            return false;
        }

        if (classe == "Mago") {

            int vida, direcao;

            if (!(arquivo >> vida >> direcao)) {
                return false;
            }
            
            Mago* pM = criarMagos(x, y, vida);

            pM->setDirecao(direcao);
            pM->setVelocidade(velX, velY);
            pM->setNoAr(noAr);
        }

        else if (classe == "Barril") {

            bool danoso;

            if (!(arquivo >> danoso)) {
                return false;
            }

            Barril* pB = criarBarril(x, y, danoso);

            pB->setVelocidade(velX, velY);
            pB->setNoAr(noAr);
        }

        else {

            if (!carregarComum(arquivo, classe,
                               x, y, velX, velY, noAr)) {
                return false;
            }
        }
    }

    return arquivo.eof();
}

}
}
