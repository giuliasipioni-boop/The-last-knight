#include "fogueira.h"
#include "gerenciador_grafico.h"
#include "jogador.h"

namespace TheLastKnights {
namespace Entidades {
namespace Obstaculos {

Fogueira::Fogueira(float x, float y): Obstaculo(x, y, true), dano(1) {
    if (pGG != nullptr) {
        pGG->aplicarTextura(this, "fogueira");
    }
}

Fogueira::~Fogueira() {
}

void Fogueira::executar(){
    aplicarFisica();
    if (rand() % 10000000 == 1){
        danoso = false;
    }
}

void Fogueira::salvar(std::ostream& arquivo){
    arquivo << id << " Fogueira ";
    Obstaculo::salvaDataBuffer(arquivo);
    arquivo << "\n";
}

void Fogueira::obstaculizar(Personagens::Personagem* pP) {

    if (pP != nullptr && !pP->morto()) {

        pP->setVelocidade(0.0, pP->getVelocidadeY());

        if (ehDanoso()) {
            Personagens::Jogador* pJ = dynamic_cast<Personagens::Jogador*>(pP);

            if (pJ != nullptr) {
                for (int i=0; i < dano && !pJ->morto(); i++)
                    pJ->Dano();
            }
        }
    }
}

}
}
}
