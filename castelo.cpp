#include "castelo.h"
#include "rei.h"
#include "projetil.h"
#include "fogueira.h"
#include "stdafx.h"
#include <map>

namespace TheLastKnights {
namespace Fases {

using namespace Entidades;
using namespace Personagens;
using namespace Obstaculos;

Castelo::Castelo(): Fase(), MaxReis(5){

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

    const float posicoes[6][2] = {

        {620.0, 450.0},
        {690.0, 30.0},
        {1180.0, 450.0},
        {490.0, 80.0},
        {850.0, 450.0},
        {380.0, 450.0}
    };

    for (int i = 0; i < quantidade; i++) {

        criarReis(
            posicoes[i][0],
            posicoes[i][1], 3);
    }
}

void Castelo::criarProjeteis(){

    const int tamanho = lista_ents.getTamanho();

    for (int i = 0; i < tamanho; i++) {

        Rei* pR = dynamic_cast<Rei*>(lista_ents[i]);

        if (pR != nullptr) {

            Projetil* pProj = pR->getProjetil();

            if (pProj != nullptr &&
                !pProj->estaAssociado()) {

                pProj->setEscala(0.04);

                adicionarEntidade(pProj);
                GC.incluirProjetil(pProj);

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

    int quantidade = 3 + rand() % 3;

    const float posicoes[5][2] = {

        {450.0, 550.0},
        {730.0, 550.0},
        {1000.0, 550.0},
        {580.0, 550.0},
        {1150.0, 550.0}
    };

    for (int i = 0; i < quantidade; i++) {

        criarFogueiras(
            posicoes[i][0],
            posicoes[i][1], true);
    }
}

void Castelo::executar(){

    lista_ents.executar();
    criarProjeteis();
    GC.executar();
}

// Adaptado do codigo do monitor Stalingrado
Rei* Castelo::criarReis(
    float x, float y, int vida){

    Rei* pR = new Rei(x, y);

    pR->setVida(vida);
    pR->setEscala(0.4);
    pR->virar(false);
    pR->setJogadores(pJog1, pJog2);

    GC.incluirInimigo(pR);
    adicionarEntidade(pR);

    return pR;
}

// Adaptado do codigo do monitor Stalingrado
Fogueira* Castelo::criarFogueiras(
    float x, float y, bool danoso){

    Fogueira* pF = new Fogueira(x, y);

    pF->setDanoso(danoso);
    pF->setEscala(0.25);

    GC.incluirObstaculo(pF);
    adicionarEntidade(pF);

    return pF;
}

// Cria um projetil recuperado do arquivo
Projetil* Castelo::criarProjeteis(
    float x, float y, float velX, float velY,
    bool ativo){

    Projetil* pP = new Projetil(x, y, velX, velY);

    pP->setEscala(0.04);
    pP->setAsssociado(true);

    if (!ativo) {
        pP->desativar();
    }

    GC.incluirProjetil(pP);
    adicionarEntidade(pP);

    return pP;
}

// Adaptado do codigo do monitor Stalingrado
bool Castelo::carregarSalvo(std::istream& arquivo){

    int id;
    std::string classe;

    float x, y, velX, velY;
    bool noAr;

    std::map<int, Projetil*> projeteis;
    std::map<Rei*, int> reis;

    while (arquivo >> id >> classe) {

        if (!(arquivo >> x >> y >> velX >> velY >> noAr)) {
            return false;
        }

        if (classe == "Rei") {
            int vida, direcao;
            bool lancouProjetil;
            float tempoLancamento;
            int idProjetil;

            if (!(arquivo >> vida >> direcao
                          >> lancouProjetil
                          >> tempoLancamento
                          >> idProjetil)) {
                return false;
            }

            Rei* pR = criarReis(x, y, vida);

            pR->setDirecao(direcao);
            pR->setVelocidade(velX, velY);
            pR->setNoAr(noAr);

            pR->setLancouProjetil(lancouProjetil);
            pR->setTempoLancamento(tempoLancamento);

            reis[pR] = idProjetil;
        }

        else if (classe == "Fogueira") {

            bool danoso;

            if (!(arquivo >> danoso)) {
                return false;
            }

            Fogueira* pF = criarFogueiras(x, y, danoso);

            pF->setVelocidade(velX, velY);
            pF->setNoAr(noAr);
        }

        else if (classe == "Projetil") {

            bool ativo;

            if (!(arquivo >> ativo)) {
                return false;
            }

            Projetil* pP = criarProjeteis(
                x, y, velX, velY, ativo);

            pP->setNoAr(noAr);

            projeteis[id] = pP;
        }

        else {

            if (!carregarComum(arquivo, classe,
                               x, y, velX, velY, noAr)) {
                return false;
            }
        }
    }

    if (!arquivo.eof()) {
        return false;
    }

    // Recupera os relacionamentos dos reis
    for (auto it = reis.begin(); it != reis.end(); it++) {

        Rei* pR = it->first;
        int idProjetil = it->second;

        if (idProjetil != -1) {

            if (projeteis.count(idProjetil) == 0) {
                return false;
            }

            pR->setProjetil(projeteis[idProjetil]);
        }
    }

    return true;
}

}
}
