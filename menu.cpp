#include "menu.h"
#include "gerenciador_grafico.h"
#include "jogo.h"
#include "stdafx.h"

#define FONTE "imagens/fonte.ttf"

namespace TheLastKnights {
using namespace std;

Menu::Menu(): Ente(), pJog(nullptr), nJog(1),faseSelecionada(1), acao(0), jogoPausado(false){
}

Menu::~Menu() {
}


bool Menu::carregarMenu() {
    if (!pGG->aplicarTextura(this, "menu")) {
        return false;
    }
    if (!fonteMenu.loadFromFile(FONTE)) {
        return false;
    }
    posicionarTextos();
    return true;
}


void Menu::posicionarTextos() {
    
    textos.clear();
    const string opcoes[6] = {
        "1 jogador",
        "2 jogadores",
        "Masmorra",
        "Castelo",
        "Continuar",
        "Ranking"
    };
    const float posicoes[6][2] = {
        {150.0, 300.0},
        {440.0, 300.0},
        {150.0, 500.0},
        {440.0, 500.0},
        {950.0, 300.0},
        {950.0, 450.0}
    };
    for (int i = 0; i < 6; i++) {
        sf::Text texto(opcoes[i], fonteMenu, 35);
        sf::FloatRect limites = texto.getLocalBounds();
        texto.setOrigin(limites.left + limites.width / 2.0,limites.top + limites.height / 2.0);
        texto.setPosition(posicoes[i][0],posicoes[i][1]);
        textos.push_back(texto);
    }
}


bool Menu::cliqueEmOpcao(sf::RenderWindow& janela,sf::Text& texto) {
    sf::Vector2f mouse = janela.mapPixelToCoords(sf::Mouse::getPosition(janela));
    return texto.getGlobalBounds().contains(mouse);
}


void Menu::executar() {
    acao = 0;
    if (pGG == nullptr) {
        return;
    }
    if (!carregarMenu()) {
        pGG->getJanela().close();
        return;
    }
    
    sf::RenderWindow& janela = pGG->getJanela();
    
    sf::Text titulo("The Last Knights", fonteMenu, 75);
    titulo.setPosition(330.0, 70.0);
    
    sf::Text jogadores("Jogadores", fonteMenu, 55);
    jogadores.setPosition(190.0, 200.0);
    
    sf::Text fases("Fases", fonteMenu, 55);
    fases.setPosition(245.0, 400.0);
    
    while (janela.isOpen()) {
        sf::Event evento;
        while (janela.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                janela.close();
                return;
            }
            
            if (evento.type == sf::Event::KeyPressed) {
                if (evento.key.code == sf::Keyboard::Enter) {

                    if (pJog != nullptr){
                        pJog->setNJog(nJog);
                        pJog->setFaseAtual(faseSelecionada);

                        acao = 1;
                        return;
                    }
                }
                
                if (evento.key.code == sf::Keyboard::Escape && jogoPausado) {
                    acao = 2;
                    return;
                }
            }
            
            if (evento.type == sf::Event::MouseButtonPressed && evento.mouseButton.button == sf::Mouse::Left) {
                for (int i = 0; i < 6; i++) {
                    if (cliqueEmOpcao(janela, textos[i])) {
                        switch (i) {
                            case 0:
                                nJog = 1;
                                break;
                            case 1:
                                nJog = 2;
                                break;
                            case 2:
                                faseSelecionada = 1;
                                break;
                            case 3:
                                faseSelecionada = 2;
                                break;
                            case 4:
                                acao = 2;
                                return;
                            case 5:
                                mostrarRanking();
                                break;
                        }
                        break;
                    }
                }
            }
        }
        if (!janela.isOpen()) {
            return;
        }
        
        
        for (int i = 0; i < 6; i++) {
            textos[i].setFillColor(sf::Color::White);
        }
        textos[nJog - 1].setFillColor(sf::Color::Yellow);
        textos[faseSelecionada + 1].setFillColor(sf::Color::Yellow);
        
        pGG->limparTela();
        pGG->desenharEnte(this);
        pGG->desenharFigura(titulo);
        pGG->desenharFigura(jogadores);
        pGG->desenharFigura(fases);
        
        for (int i = 0; i < 6; i++) {
            pGG->desenharFigura(textos[i]);
        }
        pGG->mostrarJogo();
    }
}

void Menu::setJogo(Jogo* pJ){
    pJog = pJ;
}

int Menu::getAcao() const {
    return acao;
}

void Menu::setJogoPausado(bool pausado) {
    jogoPausado = pausado;
}

bool Menu::salvarRanking(string nome, float pontos) {
    
    ofstream arquivo("ranking.txt", ios::app);
    
    if (!arquivo.is_open()) {
        return false;
    }
    
    arquivo << pontos << " " << nome << endl;
    arquivo.close();
    return !arquivo.fail();
}

void Menu::mostrarRanking() {
    
    sf::RenderWindow& janela = pGG->getJanela();
    
    ifstream arquivo("ranking.txt");
    vector<float> pontuacoes;
    vector<string> nomes;
    
    float pontos;
    string nome;
    
    while (arquivo >> pontos) {
        getline(arquivo >> ws, nome);
        pontuacoes.push_back(pontos);
        nomes.push_back(nome);
    }
    
    arquivo.close();
    
    
    for (int i = 0; i < pontuacoes.size(); i++) {
        
        for (int j = i + 1; j < pontuacoes.size(); j++) {
            
            if (pontuacoes[j] > pontuacoes[i]) {
                swap(pontuacoes[i], pontuacoes[j]);
                swap(nomes[i], nomes[j]);
            }
        }
    }
    
    sf::Text titulo("Ranking", fonteMenu, 60);
    titulo.setPosition(520.0, 60.0);
    
    sf::Text voltar("Voltar", fonteMenu, 35);
    voltar.setPosition(570.0, 620.0);
    
    while (janela.isOpen()) {
        
        sf::Event evento;
        while (janela.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                janela.close();
                return;
            }
            if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::Escape) {
                return;
            }
            if (evento.type == sf::Event::MouseButtonPressed && evento.mouseButton.button == sf::Mouse::Left) {
                
                if (cliqueEmOpcao(janela, voltar)) {
                    return;
                }
            }
        }
        
        pGG->limparTela();
        pGG->desenharEnte(this);
        pGG->desenharFigura(titulo);
        pGG->desenharFigura(voltar);
        
        for (int i = 0; i < pontuacoes.size(); i++) {
            
            string linha = nomes[i];
            linha += " - ";
            linha += to_string(int(pontuacoes[i]));
            
            sf::Text texto(linha, fonteMenu, 35);
            
            texto.setPosition(350.0, 180.0 + i * 75.0);
            
            pGG->desenharFigura(texto);
        }
        
        pGG->mostrarJogo();
    }
}

void Menu::mostrarPontuacao(float pontos) {
    
    if (pGG == nullptr) {
        return;
    }
    
    sf::RenderWindow& janela = pGG->getJanela();
    string nome;
    
    sf::Text titulo("Pontuacao", fonteMenu, 55);
    titulo.setPosition(480.0, 150.0);
    
    sf::Text pontuacao(to_string(int(pontos)), fonteMenu, 55);
    pontuacao.setPosition(540.0, 250.0);
    
    sf::RectangleShape caixa(sf::Vector2f(500.0, 60.0));
    caixa.setPosition(390.0, 380.0);
    caixa.setFillColor(sf::Color(40, 30, 50));
    caixa.setOutlineThickness(2.0);
    caixa.setOutlineColor(sf::Color::White);
    
    sf::Text textoNome("", fonteMenu, 32);
    textoNome.setPosition(405.0, 390.0);
    
    while (janela.isOpen()) {
        sf::Event evento;
        
        while (janela.pollEvent(evento)) {
            
            if (evento.type == sf::Event::Closed) {
                janela.close();
                return;
            }
            
            if (evento.type == sf::Event::TextEntered) {
                if (evento.text.unicode == 8 && !nome.empty()) {
                    nome.pop_back();
                }
                else if (evento.text.unicode >= 32 && evento.text.unicode < 127 && nome.size() < 18) {
                    nome += char(evento.text.unicode);
                }
            }
            
            if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::Enter) {
                if (!nome.empty() && salvarRanking(nome, pontos)) {
                    return;
                }
            }
        }
        
        textoNome.setString(nome);
        
        pGG->limparTela();
        pGG->desenharEnte(this);
        pGG->desenharFigura(titulo);
        pGG->desenharFigura(pontuacao);
        pGG->desenharFigura(caixa);
        pGG->desenharFigura(textoNome);
        
        pGG->mostrarJogo();
    }
}
}
