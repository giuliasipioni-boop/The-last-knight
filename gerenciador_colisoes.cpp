#include "gerenciador_colisoes.h"
#include "entidade.h"
#include "jogador.h"
#include "inimigo.h"
#include "esqueleto.h"
#include "mago.h"
#include "obstaculo.h"
#include "plataforma.h"
#include "projetil.h"
#include "chao.h"

#include "stdafx.h"

namespace TheLastKnights {
namespace Gerenciadores {

using namespace std;
using namespace Entidades;
using namespace Personagens;
using namespace Obstaculos;

// Codigo baseado no do monitor Vitor Colatusso
// com adaptacoes para o funcionamento do jogo.

Gerenciador_colisoes::Gerenciador_colisoes(Jogador* pJ1, Jogador* pJ2):LIs(), LOs(), LPs(), pJog1(pJ1), pJog2(pJ2), pChao(nullptr), larguraTela(1280.0), topoChao(620.0), tempo(0.0), tempoDano1(0.0),tempoDano2(0.0) {

}

Gerenciador_colisoes::~Gerenciador_colisoes(){
    pJog1 = pJog2 = nullptr;

    LIs.clear();
    LOs.clear();
    LPs.clear();
}


void Gerenciador_colisoes::incluirChao(Chao* pC){
    pChao = pC;
}

// Codigo do monitor Vitor Colatusso
bool Gerenciador_colisoes::verificarColisao(const Entidade* pe1, const Entidade* pe2) const {
    if (pe1 == nullptr || pe2 == nullptr) {
        return false;
    }

    return getLimites(pe1).intersects(getLimites(pe2));
}


void Gerenciador_colisoes::tratarColisoesChaoObstaculos(){

    for (list<Obstaculo*>::iterator it = LOs.begin(); it != LOs.end(); ++it) {
        if (dynamic_cast<Plataforma*>(*it) == nullptr) {

            colisoesChao(*it);
        }
    }
}

// Codigo do monitor Vitor Colatusso
// Adaptado utilizando intersects() da SFML
void Gerenciador_colisoes::resolverColisaoCinematica(Entidade* pJ, Entidade* pE){

    sf::FloatRect caixaJog = getLimites(pJ);
    sf::FloatRect caixaObs = getLimites(pE);
    sf::FloatRect intersecao;

    if (caixaJog.intersects(caixaObs, intersecao)) {
        // Colisao horizontal
        if (intersecao.width < intersecao.height) {
            if (caixaJog.left + caixaJog.width / 2.0 < caixaObs.left + caixaObs.width / 2.0) {

                moverPos(pJ, caixaObs.left - (caixaJog.left + caixaJog.width), 0.0);
            }
            else {
                moverPos(pJ, caixaObs.left + caixaObs.width - caixaJog.left, 0.0);
            }
        }

        // Colisao vertical
        else {

            if (caixaJog.top + caixaJog.height / 2.0 < caixaObs.top + caixaObs.height / 2.0) {
                moverPos(pJ, 0.0, caixaObs.top - (caixaJog.top + caixaJog.height));

                if (pJ->getVelocidadeY() >= 0.0) {
                    pJ->pousar(pJ->getPosicaoY());
                }
            }
            else {
                moverPos(pJ, 0.0, caixaObs.top +caixaObs.height - caixaJog.top);
                pJ->setVelocidade(pJ->getVelocidadeX(), 0.0);
            }
        }
    }
}


// Codigo do monitor Vitor Colatusso
void Gerenciador_colisoes::tratarColisoesJogsObstaculos(){

    for (list<Obstaculo*>::iterator it = LOs.begin(); it != LOs.end(); ++it) {

        if (pJog1 != nullptr && !pJog1->morto() && verificarColisao(pJog1, *it)) {
            resolverColisaoCinematica(pJog1, *it);

            if ((*it)->ehDanoso() && tempoDano1 <= 0.0) {
                (*it)->obstaculizar(pJog1);

                tempoDano1 = 2.0;
            }
        }

        if (pJog2 != nullptr && !pJog2->morto() && verificarColisao(pJog2, *it)) {
            resolverColisaoCinematica(pJog2, *it);

            if ((*it)->ehDanoso() && tempoDano2 <= 0.0) {
                (*it)->obstaculizar(pJog2);

                tempoDano2 = 2.0;
            }
        }
    }
}

void Gerenciador_colisoes::tratarColisoesJogsInimigos(){

    if (pJog1 != nullptr && !pJog1->morto()) {
        verificarLimites(pJog1);
    }

    if (pJog2 != nullptr && !pJog2->morto()) {
        verificarLimites(pJog2);
    }

    for (Inimigo* pI : LIs) {
        
        if (pI->morto()) {
            continue;
        }

        verificarLimites(pI);
        // Jogador 1
        if (pJog1 != nullptr && !pJog1->morto()) {
            sf::FloatRect areaJog = getLimites(pJog1);
            areaJog.left -= 30.0;
            areaJog.width += 60.0;

            // Dano do jogador ao inimigo
            if (pJog1->estaAtacando() && areaJog.intersects(getLimites(pI)) && (pI->getPosicaoX() - pJog1->getPosicaoX()) * pJog1->getLadoAtaque() >= 0.0) {
                pI->Dano();
            }

            // Dano do inimigo ao jogador
            if (!pI->morto() && verificarColisao(pJog1, pI) && tempoDano1 <= 0.0) {
                pI->danificar(pJog1);
                tempoDano1 = 2.0;
            }
        }

        // Jogador 2
        if (pJog2 != nullptr && !pJog2->morto() && !pI->morto()) {
            sf::FloatRect areaJog = getLimites(pJog2);
            areaJog.left -= 30.0;
            areaJog.width += 60.0;

            // Dano do jogador ao inimigo
            if (pJog2->estaAtacando() && areaJog.intersects(getLimites(pI)) && (pI->getPosicaoX() - pJog2->getPosicaoX()) * pJog2->getLadoAtaque() >= 0.0) {
                pI->Dano();
            }

            // Dano do inimigo ao jogador
            if (!pI->morto() && verificarColisao(pJog2, pI) && tempoDano2 <= 0.0) {
                pI->danificar(pJog2);
                tempoDano2 = 2.0;
            }
        }
    }

    if (pJog1 != nullptr) {
        pJog1->setAtacando(false);
    }

    if (pJog2 != nullptr) {
        pJog2->setAtacando(false);
    }
}

// Codigo do monitor Vitor Colatusso
// Era colisaoBorda()
void Gerenciador_colisoes::verificarLimites(Personagem* pP){
    sf::FloatRect caixa = getLimites(pP);
    float correcaoX = 0.0;

    // Limite esquerdo
    if (caixa.left < 0.0) {
        correcaoX = -caixa.left;
    }

    // Limite direito
    else if (caixa.left + caixa.width > larguraTela) {
        correcaoX = larguraTela - caixa.left - caixa.width;
    }

    if (correcaoX != 0.0) {
        moverPos(pP, correcaoX, 0.0);
        pP->setVelocidade(0.0, pP->getVelocidadeY());
        Esqueleto* pE = dynamic_cast<Esqueleto*>(pP);

        if (pE != nullptr) {
            pE->inverterDirecao();
        }
    }

    // Limite superior
    if (caixa.top < 0.0) {

        moverPos(pP, 0.0, -caixa.top);
        pP->setVelocidade(pP->getVelocidadeX(), 0.0);
    }
}

// Codigo do monitor Vitor Colatusso
void Gerenciador_colisoes::tratarColisoesJogsProjeteis(){

    for (set<Projetil*>::iterator it = LPs.begin(); it != LPs.end(); ++it) {
        if (!(*it)->estaAtivo()) {
            continue;
        }

        sf::FloatRect caixa = getLimites(*it);

        // Verifica colisao com o chao e limites
        if (caixa.top + caixa.height >= topoChao || caixa.left + caixa.width < 0.0 || caixa.left > larguraTela) {
            (*it)->desativar();

            continue;
        }

        if (pJog1 != nullptr && !pJog1->morto() && verificarColisao(pJog1, *it)) {
            (*it)->danificar(pJog1);
        }

        if ((*it)->estaAtivo() && pJog2 != nullptr && !pJog2->morto() && verificarColisao(pJog2, *it)) {
            (*it)->danificar(pJog2);
        }
    }
}

// Codigo do monitor Vitor Colatusso
void Gerenciador_colisoes::colisoesChao(Entidade* pE){

    if (pChao == nullptr || pE == nullptr) {
        return;
    }

    sf::FloatRect caixa = getLimites(pE);

    float fundo = caixa.top + caixa.height;
    float yChao = pChao->getPosicaoY();

    if (fundo >= yChao &&pE->getVelocidadeY() >= 0.0) {
        pE->pousar(pE->getPosicaoY() + yChao - fundo);
    }
}

// Codigo do monitor Vitor Colatusso
void Gerenciador_colisoes::incluirInimigo(Inimigo* pI){

    LIs.push_back(pI);
}

// Codigo do monitor Vitor Colatusso
void Gerenciador_colisoes::incluirObstaculo(Obstaculo* pO){

    LOs.push_back(pO);
}

// Codigo do monitor Vitor Colatusso
void Gerenciador_colisoes::incluirProjetil(Projetil* pP){

    LPs.insert(pP);
}


sf::FloatRect Gerenciador_colisoes::getLimites(const Entidade* pE) const {

    if (pE == nullptr) {
        return sf::FloatRect();
    }

    if (pE == pChao) {
        return sf::FloatRect(0.0, topoChao,larguraTela, 720.0 - topoChao);
    }

    return static_cast<const sf::Sprite&>(pE->getFigura()).getGlobalBounds();
}

void Gerenciador_colisoes::moverPos(Entidade* pe, float dx, float dy){

    pe->setPosicao(pe->getPosicaoX() + dx,pe->getPosicaoY() + dy);
}

void Gerenciador_colisoes::tratarColisoesInimObstaculos(){

    for (Inimigo* pI : LIs) {

        if (pI->morto()) {
            continue;
        }

        for (Obstaculo* pO : LOs) {

            sf::FloatRect inimigo = getLimites(pI);
            sf::FloatRect obstaculo = getLimites(pO);
            sf::FloatRect intersecao;

            if (inimigo.intersects(obstaculo, intersecao)) {

                float distX = (inimigo.left + inimigo.width / 2.0) - (obstaculo.left + obstaculo.width / 2.0);

                resolverColisaoCinematica(pI, pO);

                if (intersecao.width < intersecao.height && distX * pI->getVelocidadeX() < 0.0) {
                    Esqueleto* pE = dynamic_cast<Esqueleto*>(pI);
                    Mago* pM = dynamic_cast<Mago*>(pI);

                    if (pE != nullptr) {
                        pE->inverterDirecao();
                    }
                    else if (pM != nullptr) {
                        pM->pular();
                    }
                }
            }
        }
    }
}

void Gerenciador_colisoes::setJog1(Jogador* pJ){
    pJog1 = pJ;
}

void Gerenciador_colisoes::setJog2(Jogador* pJ){
    pJog2 = pJ;
}

void Gerenciador_colisoes::setLimites(float largura, float chao){
    larguraTela = largura;
    topoChao = chao;
}

void Gerenciador_colisoes::setTempo(float dt){
    tempo = dt;
}

void Gerenciador_colisoes::tratarColisoesChaoPersonagens(){

    if (pJog1 != nullptr && !pJog1->morto()) {
        colisoesChao(pJog1);
    }

    if (pJog2 != nullptr && !pJog2->morto()) {
        colisoesChao(pJog2);
    }
    
    for (Inimigo* pI : LIs) {
        if (!pI->morto()) {
            colisoesChao(pI);
        }
    }
}

void Gerenciador_colisoes::executar(){

    if (tempoDano1 > 0.0) {
        tempoDano1 -= tempo;
    }

    if (tempoDano2 > 0.0) {
        tempoDano2 -= tempo;
    }

    tratarColisoesChaoObstaculos();
    tratarColisoesChaoPersonagens();
    tratarColisoesJogsInimigos();
    tratarColisoesJogsProjeteis();
    tratarColisoesJogsObstaculos();
    tratarColisoesInimObstaculos();
}

}
}
