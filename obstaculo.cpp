#include "obstaculo.h"
namespace TheLastKnights{
namespace Entidades{
namespace Obstaculos{

Obstaculo::Obstaculo(float x, float y, bool danoso): Entidade(x, y), danoso(danoso) {
}

Obstaculo::~Obstaculo() {
}

bool Obstaculo::ehDanoso() const {
    return danoso;
}

void Obstaculo::setDanoso(bool danoso){

    this->danoso = danoso;
}

void Obstaculo::salvaDataBuffer(std::ostream& arquivo){
    Entidade::salvaDataBuffer(arquivo);
    arquivo << danoso << " ";
    
}

}
}
}
