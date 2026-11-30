#include "jogo.h"
#include "ente.h"
#include "stdafx.h"

#include "esqueleto.h"
#include "mago.h"
#include "rei.h"
#include "plataforma.h"
#include "barril.h"
#include "fogueira.h"
#include "chao.h"
#include "projetil.h"


namespace TheLastKnights {

Jogo::Jogo(): GG(), GE(nullptr), pJog1(nullptr),pJog2(nullptr), pFaseAtual(nullptr), faseAtual(1), menu(), nJog(1){

    Ente::setGG(&GG);
    menu.setJogo(this);
}

Jogo::~Jogo(){
    delete GE;
    delete pFaseAtual;
    delete pJog1;
    delete pJog2;
    Ente::setGG(nullptr);
}

void Jogo::executar(){
    while (GG.jogoAberto()){
        menu.setJogoPausado(false);
        menu.executar();
        
        if (!GG.jogoAberto()){
            break;
        }
        
        float tempoTotal = 0.0;
        float pontosTotal = 0.0;
        
        if (menu.getAcao() == 2){
            if (!carregarSave(tempoTotal, pontosTotal)){
                delete pFaseAtual;
                pFaseAtual = nullptr;
                delete pJog1;
                pJog1 = nullptr;
                delete pJog2;
                pJog2 = nullptr;
                continue;
            }
        }
        
        else if (menu.getAcao() == 1){
            
            pJog1 = new Entidades::Personagens::Jogador(40.0, 300.0, 1);
            if (nJog == 2){
                pJog2 = new Entidades::Personagens::Jogador(125.0, 300.0, 2);
            }
            if (faseAtual == 1){
                pFaseAtual = new Fases::Masmorra();
            }
            else{
                pFaseAtual = new Fases::Castelo();
            }
            pFaseAtual->inicializar();
        }
        else{
            continue;
        }
        
        GE = new Gerenciadores::Gerenciador_eventos(&GG.getJanela(), pJog1, pJog2);
        pFaseAtual->setJogadores(pJog1, pJog2);
        relogio.restart();
        
        
        while (GG.jogoAberto()){
            float dt = relogio.restart().asSeconds();
            GE->executar();
            
            
            if (!GG.jogoAberto()){
                salvar(tempoTotal, pontosTotal);
                break;
            }
            
            
            if (GE->estaPausado()){
                dt = 0.0;
                continue;
            }
            
            tempoTotal += dt;
            pJog1->setTempo(dt);
            
            if (pJog2 != nullptr){
                pJog2->setTempo(dt);
            }
            
            pFaseAtual->setTempo(dt);
            pJog1->executar();
            
            if (pJog2 != nullptr){
                pJog2->executar();
            }
            pFaseAtual->executar();
            
            // DERROTA
            if (pJog1->morto() && (pJog2 == nullptr || pJog2->morto())) {
                std::remove("save.txt");
                break;
            }
            
            // VITORIA
            if (pFaseAtual->vitoria()){
                pFaseAtual->calcularPontos(tempoTotal);
                pontosTotal += pFaseAtual->getPontos();
                
                // Venceu a Masmorra
                if (faseAtual == 1) {
                    delete pFaseAtual;
                    
                    pFaseAtual = new Fases::Castelo();
                    
                    pJog1->setVida(10);
                    if (pJog2 != nullptr){
                        pJog2->setVida(10);
                    }
                    
                    pFaseAtual->inicializar();
                    pFaseAtual->setJogadores(pJog1, pJog2);
                    
                    faseAtual = 2;
                    tempoTotal = 0.0;
                    relogio.restart();
                    continue;
                }
                
                // Venceu o Castelo
                else if (faseAtual == 2){
                    menu.mostrarPontuacao(pontosTotal);
                    std::remove("save.txt");
                    break;
                }
            }
            
            
            GG.iniciarImagJogo();
            pFaseAtual->desenharEntidades();
            if (pJog1 != nullptr && !pJog1->morto()) {
                pJog1->desenhar();
            }
            if (pJog2 != nullptr && !pJog2->morto()) {
                pJog2->desenhar();
            }
            GG.mostrarJogo();
        }
        
        delete GE;
        GE = nullptr;
        delete pFaseAtual;
        pFaseAtual = nullptr;
        delete pJog1;
        pJog1 = nullptr;
        delete pJog2;
        pJog2 = nullptr;
    }
}

void Jogo::setNJog(int nJog){
    this->nJog = nJog;
}

void Jogo::setFaseAtual(int fase){
    faseAtual = fase;
}

// Adaptado do codigo do Peteco
void Jogo::salvar(float tempoTotal, float pontosTotal){
    std::ofstream arquivo("save.txt");
    if (!arquivo.is_open()) {
        return;
    }
    arquivo << faseAtual << " "
            << nJog << " "
            << tempoTotal << " "
            << pontosTotal << "\n";

    if (pJog1 != nullptr) {
        pJog1->salvar(arquivo);
    }
    if (pJog2 != nullptr) {
        pJog2->salvar(arquivo);
    }

    if (pFaseAtual != nullptr) {
        pFaseAtual->getListaEntidades()->salvar(arquivo);
    }
    arquivo.close();
}


bool Jogo::carregarSave(float& tempoTotal,float& pontosTotal){
    using namespace Entidades;
    using namespace Personagens;
    using namespace Obstaculos;
    try {
        
        std::ifstream arquivo("save.txt");
        if (!arquivo.is_open()) {
            return false;
        }
        
        // Recupera os dados gerais da partida
        if (!(arquivo >> faseAtual >> nJog >> tempoTotal >> pontosTotal)) {
            return false;
        }
        if ((faseAtual != 1 && faseAtual != 2) ||
            (nJog != 1 && nJog != 2)) {
            return false;
        }

        for (int i = 0; i < nJog; i++) {
            int id, vida, num, direcao, ladoAtaque;
            std::string classe;
            float x, y, velX, velY;
            bool noAr, atacando;
            if (!(arquivo >> id >> classe >> x >> y >> velX >> velY >> noAr >> vida >> num >> direcao >> ladoAtaque >> atacando) || classe != "Jogador" || num != i + 1) {
                return false;
            }
            if (num == 1) {
                pJog1 = new Jogador(x, y, velX, velY, noAr, vida, num, direcao,ladoAtaque, atacando);
            }
            else {
                pJog2 = new Jogador(x, y, velX, velY, noAr, vida, num, direcao, ladoAtaque, atacando);
            }
        }
    
        if (faseAtual == 1) {
            pFaseAtual = new Fases::Masmorra();
        }
        else {
            pFaseAtual = new Fases::Castelo();
        }
        
        
        std::map<int, Projetil*> projeteis;
        std::vector<Rei*> reis;
        std::vector<int> idsProjeteis;
        int id;
        std::string classe;
        float x, y, velX, velY;
        bool noAr;
        
        
        while (arquivo >> std::ws, !arquivo.eof()) {
            if (!(arquivo >> id >> classe >> x >> y >> velX >> velY >> noAr)) {
                return false;
            }
            
            // ESQUELETO
            if (classe == "Esqueleto") {
                int vida, direcao;
                if (!(arquivo >> vida >> direcao)) {
                    return false;
                }
                Esqueleto* pE = new Esqueleto(x, y);
                pE->setVida(vida);
                pE->setEscala(0.8);
                pE->setDirecao(direcao);
                pE->virar(direcao == 1);
                pE->setVelocidade(velX, velY);
                pE->setNoAr(noAr);
                pFaseAtual->adicionarEntidade(pE);
                pFaseAtual->incluirGCInimigo(pE);
            }
            
            // MAGO
            else if (classe == "Mago" && faseAtual == 1) {
                int vida, direcao;
                if (!(arquivo >> vida >> direcao)) {
                    return false;
                }
                Mago* pM = new Mago(x, y);
                pM->setVida(vida);
                pM->setEscala(0.55);
                pM->setDirecao(direcao);
                pM->virar(direcao == 1);
                pM->setVelocidade(velX, velY);
                pM->setNoAr(noAr);
                pFaseAtual->adicionarEntidade(pM);
                pFaseAtual->incluirGCInimigo(pM);
            }
            
            // REI
            else if (classe == "Rei" && faseAtual == 2) {
                int vida, direcao, idProjetil;
                bool lancouProjetil;
                float tempoLancamento;
                if (!(arquivo >> vida >> direcao
                              >> lancouProjetil
                              >> tempoLancamento
                              >> idProjetil)) {
                    return false;
                }
                
                Rei* pR = new Rei(x, y);
                pR->setVida(vida);
                pR->setEscala(0.4);
                pR->setDirecao(direcao);
                pR->virar(direcao == 1);
                pR->setVelocidade(velX, velY);
                pR->setNoAr(noAr);
                pR->setLancouProjetil(lancouProjetil);
                pR->setTempoLancamento(tempoLancamento);
                pFaseAtual->adicionarEntidade(pR);
                pFaseAtual->incluirGCInimigo(pR);
                reis.push_back(pR);
                idsProjeteis.push_back(idProjetil);
            }
            
            // PLATAFORMA
            else if (classe == "Plataforma") {
                bool danoso;
                if (!(arquivo >> danoso)) {
                    return false;
                }
                
                Plataforma* pA = new Plataforma(x, y);
                pA->setDanoso(danoso);
                pA->setVelocidade(velX, velY);
                pA->setNoAr(noAr);
                pFaseAtual->adicionarEntidade(pA);
                pFaseAtual->incluirGCObstaculo(pA);
            }
            
            // BARRIL
            else if (classe == "Barril" && faseAtual == 1) {
                bool danoso;
                if (!(arquivo >> danoso)) {
                    return false;
                }
                
                Barril* pB = new Barril(x, y);
                pB->setDanoso(danoso);
                pB->setEscala(0.25);
                pB->setVelocidade(velX, velY);
                pB->setNoAr(noAr);
                pFaseAtual->adicionarEntidade(pB);
                pFaseAtual->incluirGCObstaculo(pB);
            }
            
            // FOGUEIRA
            else if (classe == "Fogueira" && faseAtual == 2) {
                bool danoso;
                if (!(arquivo >> danoso)) {
                    return false;
                }
                
                Fogueira* pF = new Fogueira(x, y);
                pF->setDanoso(danoso);
                pF->setEscala(0.25);
                pF->setVelocidade(velX, velY);
                pF->setNoAr(noAr);
                pFaseAtual->adicionarEntidade(pF);
                pFaseAtual->incluirGCObstaculo(pF);
            }
            
            // CHAO
            else if (classe == "Chao") {
                float largura, altura;
                if (!(arquivo >> largura >> altura)) {
                    return false;
                }
                
                Chao* pC = new Chao(x, y, largura, altura);
                pFaseAtual->adicionarEntidade(pC);
                pFaseAtual->incluirGCChao(pC);
            }
            
            // PROJETIL
            else if (classe == "Projetil" && faseAtual == 2) {
                bool ativo;
                if (!(arquivo >> ativo)) {
                    return false;
                }
                
                Projetil* pP = new Projetil(x, y, velX, velY);
                pP->setEscala(0.04);
                pP->setNoAr(noAr);
                pP->setAsssociado(true);
                if (!ativo) {
                    pP->desativar();
                }
                pFaseAtual->adicionarEntidade(pP);
                pFaseAtual->incluirGCProjetil(pP);
                projeteis[id] = pP;
            }
            else {
                return false;
            }
        }
        for (int i = 0; i < reis.size(); i++) {
            int idProjetil = idsProjeteis[i];
            if (idProjetil != -1) {
                if (projeteis.count(idProjetil) == 0) {
                    return false;
                }
                reis[i]->setProjetil(projeteis[idProjetil]);
            }
        }
        arquivo.close();
        return true;
    }
    catch (const std::exception& erro) {
        delete pFaseAtual;
        pFaseAtual = nullptr;
        delete pJog1;
        pJog1 = nullptr;
        delete pJog2;
        pJog2 = nullptr;
        return false;
    }
}
}
