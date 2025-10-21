🧑‍💻 Autor

Emanuel Rodrigues Costa Albuquerque
Estudante de Sistemas de Informação | Foco em C, C++, C#, Java e Segurança da Informação.

🪙 Licença

Este projeto é de uso livre para fins educacionais.

🚀 Como executar:

🔧 Pré-requisitos
Antes de compilar o projeto, é necessário ter instalado:
GCC (compilador C)
GTK4 (biblioteca gráfica).

🧱 Instalando dependências
🪟 (Windows) (via MSYS2)

Instale o MSYS2
https://github.com/msys2/msys2-installer/releases/download/2025-08-30/msys2-x86_64-20250830.exe - (x86-64)
https://github.com/msys2/msys2-installer/releases/download/2025-08-30/msys2-arm64-20250830.exe - (ARM 64).

Abra o terminal MSYS2 MinGW64:
Execute:
pacman -Syu
pacman -S mingw-w64-x86_64-gtk4

Depois Use o Comando Padrão de navegação de diretorios (cd) Para acessar aonde está seus arquvos.
EX: cd /c/Users/Jair\ Bolsonaro/Desktop/ChatbotC

Compilação e Execução (Windows):
gcc chatbot.c -o chatbot.exe `pkg-config --cflags --libs gtk4`
./chatbot.exe

🐧 Linux (Ubuntu/Debian):

sudo apt update
sudo apt install build-essential libgtk-4-dev

Compilação e Execução (Linux):
gcc chatbot.c -o chatbot `pkg-config --cflags --libs gtk4`
./chatbot


Estrutura do Projeto : 
Chatbot-C/
│
├── src/
│   ├── chatbot.c      -  Código principal: inicialização GTK, lógica do app, carregamento de knowledge.txt
│   ├── interface.c    -  (Futuro) Funções de interface gráfica e manipulação de widgets GTK4
│   └── logic.c        -  (Futuro) Funções de resposta e manipulação de base de conhecimento
│
├── include/
│   └── chatbot.h      -  Cabeçalhos e estruturas de dados globais (typedefs, funções, variáveis)
│
├── knowledge.txt      -  Base de conhecimento com perguntas e respostas do chatbot
├── log_usuario.txt    -  Histórico das perguntas feitas pelo usuário
└── README.md          -  Documentação principal do projeto

















