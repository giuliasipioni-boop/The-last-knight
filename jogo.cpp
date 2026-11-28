#include "jogo.h"
#include "ente.h"
#include "stdafx.h"


namespace TheLastKnights {

Jogo::Jogo():
    GG(),
    GE(nullptr),
    pJog1(nullptr),
    pJog2(nullptr),
    pFaseAtual(nullptr),
    faseAtual(1),
    menu(),
    nJog(1) {

    Ente::setGG(&GG);
}

Jogo::~Jogo(){

    delete GE;
    delete pFaseAtual;
    delete pJog1;
    delete pJog2;

    Ente::setGG(nullptr);
}

void Jogo::executar(){

    // Loop principal
    while (GG.jogoAberto()) {

        menu.setJogoPausado(false);
        menu.executar();

        if (!GG.jogoAberto()) {
            break;
        }

        float tempoTotal = 0.0;
        float pontosTotal = 0.0;

        // Recupera partida salva
        if (menu.getAcao() == 2) {

            if (!carregarSave(tempoTotal, pontosTotal)) {
                continue;
            }
        }

        // Inicia nova partida
        else if (menu.getAcao() == 1) {

            nJog = menu.getNJog();
            faseAtual = menu.getFaseSelecionada();

            pJog1 = new Entidades::Personagens::Jogador(
                50.0, 300.0, 1);

            if (nJog == 2) {

                pJog2 = new Entidades::Personagens::Jogador(
                    150.0, 300.0, 2);
            }

            if (faseAtual == 1) {
                pFaseAtual = new Fases::Masmorra();
            }
            else {
                pFaseAtual = new Fases::Castelo();
            }

            pFaseAtual->inicializar();
        }

        else {
            continue;
        }

        // Cria o gerenciador de eventos
        GE = new Gerenciadores::Gerenciador_eventos(
            &GG.getJanela(), pJog1, pJog2);

        pFaseAtual->setJogadores(pJog1, pJog2);

        relogio.restart();

        // Loop da partida
        while (GG.jogoAberto()) {

            float dt = relogio.restart().asSeconds();

            GE->executar();

            // Salva ao fechar o jogo
            if (!GG.jogoAberto()) {

                salvar(tempoTotal, pontosTotal);

                break;
            }

            // Pausar partida
            if (GE->estaPausado()) {

                dt = 0.0;

                continue;
            }

            tempoTotal += dt;

            // Atualiza o tempo
            pJog1->setTempo(dt);

            if (pJog2 != nullptr) {
                pJog2->setTempo(dt);
            }

            pFaseAtual->setTempo(dt);

            // Executa os jogadores
            pJog1->executar();

            if (pJog2 != nullptr) {
                pJog2->executar();
            }

            // Executa a fase
            pFaseAtual->executar();

            // DERROTA
            if (pJog1->morto() &&
                (pJog2 == nullptr || pJog2->morto())) {

                std::remove("save.txt");

                break;
            }

            // VITORIA
            if (pFaseAtual->vitoria()) {

                pFaseAtual->calcularPontos(tempoTotal);

                pontosTotal += pFaseAtual->getPontos();

                // Venceu a Masmorra
                if (faseAtual == 1) {

                    delete pFaseAtual;

                    pFaseAtual = new Fases::Castelo();

                    pFaseAtual->inicializar();

                    pFaseAtual->setJogadores(pJog1, pJog2);

                    faseAtual = 2;

                    tempoTotal = 0.0;

                    relogio.restart();

                    continue;
                }

                // Venceu o Castelo
                else if (faseAtual == 2) {

                    menu.mostrarPontuacao(pontosTotal);

                    std::remove("save.txt");

                    break;
                }
            }

            // Desenha o jogo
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
        

        // Desaloca os objetos da partida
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

// Adaptado do codigo do monitor Peteco
void Jogo::salvar(float tempoTotal, float pontosTotal){

    std::ofstream arquivo("save.txt");

    if (!arquivo.is_open()) {
        return;
    }

    // Informacoes gerais da partida
    arquivo << faseAtual << " "
            << nJog << " "
            << tempoTotal << " "
            << pontosTotal << "\n";

    // Salva os jogadores
    if (pJog1 != nullptr) {
        pJog1->salvar(arquivo);
    }

    if (pJog2 != nullptr) {
        pJog2->salvar(arquivo);
    }

    // Salva as entidades da fase
    if (pFaseAtual != nullptr) {

        pFaseAtual->getListaEntidades()->salvar(arquivo);
    }

    arquivo.close();
}

// Adaptado da logica do monitor Stalingrado
bool Jogo::carregarSave(float& tempoTotal, float& pontosTotal){

    using namespace Entidades::Personagens;

    std::ifstream arquivo("save.txt");

    if (!arquivo.is_open()) {
        return false;
    }

    // Recupera os dados gerais da partida
    if (!(arquivo >> faseAtual >> nJog
                  >> tempoTotal >> pontosTotal)) {

        return false;
    }

    if ((faseAtual != 1 && faseAtual != 2) ||
        (nJog != 1 && nJog != 2)) {

        return false;
    }

    // Recupera os jogadores
    for (int i = 0; i < nJog; i++) {

        int id, vida, num, direcao, ladoAtaque;

        std::string classe;

        float x, y, velX, velY;

        bool noAr, atacando;

        if (!(arquivo >> id >> classe
                      >> x >> y >> velX >> velY
                      >> noAr >> vida >> num
                      >> direcao >> ladoAtaque
                      >> atacando)
            || classe != "Jogador" || num != i + 1) {

            delete pJog1;
            pJog1 = nullptr;

            delete pJog2;
            pJog2 = nullptr;

            return false;
        }

        if (num == 1) {

            pJog1 = new Jogador(
                x, y, velX, velY, noAr,
                vida, num, direcao,
                ladoAtaque, atacando);
        }

        else {

            pJog2 = new Jogador(
                x, y, velX, velY, noAr,
                vida, num, direcao,
                ladoAtaque, atacando);
        }
    }

    // Cria a fase vazia
    if (faseAtual == 1) {

        pFaseAtual = new Fases::Masmorra();
    }

    else {

        pFaseAtual = new Fases::Castelo();
    }

    // A fase recupera suas proprias entidades
    if (!pFaseAtual->carregarSalvo(arquivo)) {

        delete pFaseAtual;
        pFaseAtual = nullptr;

        delete pJog1;
        pJog1 = nullptr;

        delete pJog2;
        pJog2 = nullptr;

        return false;
    }

    arquivo.close();

    return true;
}

}
