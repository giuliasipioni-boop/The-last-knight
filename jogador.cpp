#include "jogador.h"
#include "gerenciador_grafico.h"

namespace TheLastKnights {
namespace Entidades {
namespace Personagens {

Jogador::Jogador(float x, float y, int num) : Personagem(x, y, 10), nJog(num),direcao(0),atacando(false), ladoAtaque(direcao){
    
    if (pGG != 0) {
        if (nJog == 1) {
            pGG->aplicarTextura(this, "jogador1");
        }
        else if (nJog == 2) {
            pGG->aplicarTextura(this, "jogador2");
        }
    }
}

//segunda construtora
Jogador::Jogador(float x, float y, float velX, float velY, bool noAr, int vida, int num, int direcao, int ladoAtaque, bool atacando):Personagem(x, y, vida),nJog(num),direcao(direcao), atacando(atacando),ladoAtaque(ladoAtaque){

    this->velX = velX;
    this->velY = velY;
    this->noAr = noAr;

    if (pGG != nullptr) {
        if (nJog == 1) {
            pGG->aplicarTextura(this, "jogador1");
        }
        else if (nJog == 2) {
            pGG->aplicarTextura(this, "jogador2");
        }
    }

    virar(ladoAtaque >= 0);
}

Jogador::~Jogador(){
}

void Jogador::setDirecao(int direcao){

    this->direcao = direcao;
    velX = 250.0f * direcao;

    if (direcao < 0) {
        ladoAtaque = -1;
        virar(false);
    }
    else if (direcao > 0) {
        ladoAtaque = 1;
        virar(true);
    }
}

void Jogador::setAtacando(bool atacando) {
    this->atacando = atacando;
}

bool Jogador::estaAtacando() const {
    return atacando;
}

int Jogador::getLadoAtaque() const {
    return ladoAtaque;
}

void Jogador::mover(){
    aplicarFisica();
}

void Jogador::executar() {
    if (!morto()) {
        mover();
    }
}

void Jogador::salvar(std::ostream& arquivo){
    arquivo << id << " Jogador ";
    Personagem::salvaDataBuffer(arquivo);
    arquivo << nJog << " "
            << direcao << " "
            << ladoAtaque << " "
            << atacando << "\n";
}


}
}
}

