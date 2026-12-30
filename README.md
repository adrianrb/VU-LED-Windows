<p align="center">
  <img src="icon128x128.png" width="112" alt="Ícone do VU LED Meter">
</p>

<h1 align="center">VU LED Meter</h1>

<p align="center">
  Medidor de nível de áudio (L/R) em LEDs, para Windows — lê a <strong>saída padrão</strong> via WASAPI loopback.
</p>

<p align="center">
  <strong>Português</strong> · <a href="docs/en_us.md">English</a>
</p>

<p align="center">
  <img alt="Windows 10/11" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6?logo=windows&logoColor=white">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white">
  <img alt="Win32" src="https://img.shields.io/badge/API-Win32%20%2B%20GDI%20%2B%20WASAPI-4B5563">
  <img alt="Sem dependências" src="https://img.shields.io/badge/depend%C3%AAncias-nenhuma-2EA043">
  <img alt="Versão" src="https://img.shields.io/badge/vers%C3%A3o-1.9.0-blue">
  <a href="https://github.com/adrianrb/VU-LED-Windows/releases/latest"><img alt="Última release" src="https://img.shields.io/github/v/release/adrianrb/VU-LED-Windows?label=release&color=2EA043"></a>
</p>

---

Um VU meter compacto e nativo para Windows: barras de LEDs para os canais
esquerdo e direito, captura do áudio que está tocando no dispositivo de saída
padrão, pico com _hold_, transparência do fundo, modo vertical, esconder ao
passar o mouse e ícone na bandeja. É um único `.exe` portátil, escrito em C++ puro (Win32/GDI/WASAPI),
sem instalador e sem bibliotecas externas.

> **Importante:** o WASAPI loopback só entrega dados quando há áudio sendo
> reproduzido. Com silêncio (ou nada tocando), as barras ficam zeradas — isso é
> o comportamento esperado, não um defeito.

<p align="center">
  <img src="docs/screenshots/transparency.png" width="600" alt="VU LED Meter com fundo semitransparente sobre um gradiente"><br>
  <sub>Transparência do fundo (exemplo sobre um gradiente)</sub>
</p>

## Índice

- [Recursos](#recursos)
- [Capturas de tela](#capturas-de-tela)
- [Download e execução](#download-e-execução)
- [Como usar](#como-usar)
- [Janela Opções](#janela-opções)
- [Preferências (VULed.ini)](#preferências-vuledini)
- [Como compilar](#como-compilar)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Detalhes técnicos](#detalhes-técnicos)
- [Solução de problemas](#solução-de-problemas)
- [Versionamento](#versionamento)
- [Créditos e licença](#créditos-e-licença)

## Recursos

- **Fonte do áudio selecionável**: "Saída padrão" (loopback do dispositivo de
  saída padrão, padrão de fábrica) ou qualquer saída/entrada ativa do Windows
  (loopback de outra saída ou microfone/entrada).
- **26 LEDs por canal**, escala de **−60 dB a 0 dB**, ataque instantâneo e
  decaimento suave (estilo VU clássico).
- **Pico com hold**: o LED da posição do pico fica aceso por ~0,7 s e depois
  desce acompanhando o nível.
- **Horizontal ou vertical**, com presets de tamanho de **25% a 400%**.
- **Esquema de cores simples** (cor única configurável) ou **por faixas**
  (verde → amarelo → vermelho).
- **Transparência do fundo** de 0% a 100%, ajustável em tempo real. LEDs, texto
  e pico permanecem opacos.
- **Esconder ao passar o mouse**: com o cursor sobre a janela, ela esvanece até
  ficar invisível e reaparece ao sair (transição suave de 200 ms).
- **Sempre visível** (topmost) e **Iniciar com o Windows** (opcional).
- **Barra de tarefas acompanha a barra de título**: com moldura o app aparece
  normalmente; sem moldura (ou com transparência) ele some da barra de tarefas.
- **Ícone na bandeja** e instância única.
- **Preferências persistentes** em `VULed.ini`, ao lado do executável.
- **Sem dependências**: um `.exe` estático de ~1,2 MB, apenas APIs do Windows.

## Capturas de tela

<p align="center">
  <img src="docs/screenshots/main-horizontal.png" width="616" alt="Janela horizontal do VU LED Meter, com LEDs verdes, amarelos e vermelhos"><br>
  <sub>Horizontal, esquema por faixas, com barra de título</sub>
</p>

| Vertical | Opções |
| :---: | :---: |
| <img src="docs/screenshots/main-vertical.png" width="150" alt="Modo vertical do VU LED Meter, em ciano"> | <img src="docs/screenshots/options.png" width="476" alt="Janela Opções do VU LED Meter"> |
| <sub>Modo vertical, esquema simples</sub> | <sub>Janela Opções</sub> |

<sub>As capturas usam níveis de exemplo para manter as barras estáveis; em
execução normal o app lê o áudio real do dispositivo padrão.</sub>

## Download e execução

1. Baixe o `VULed.exe` na
   [página de releases](https://github.com/adrianrb/VU-LED-Windows/releases/latest)
   ([download direto](https://github.com/adrianrb/VU-LED-Windows/releases/latest/download/VULed.exe)).
2. Coloque em uma pasta com permissão de escrita (por exemplo,
   `C:\Users\<você>\VULed\`) — o app grava `VULed.ini` ao lado do executável.
3. Execute. Na primeira vez o Windows SmartScreen pode avisar que o arquivo é
   de um desenvolvedor desconhecido (o `.exe` não é assinado digitalmente):
   clique em **Mais informações → Executar assim mesmo**.

Requisitos: **Windows 10 ou 11, 64 bits**. Não é necessário instalar runtime,
Visual C++ ou qualquer outra coisa.

## Como usar

| Ação | Resultado |
| --- | --- |
| Clique direito na janela | Abre o menu: `Opções...`, `Tamanho:`, `Sobre...`, `Sair` |
| Clique esquerdo no ícone da bandeja | Abre o mesmo menu |
| Duplo clique na janela | Mostra/oculta a barra de título e, junto, o botão na barra de tarefas |
| Arrastar a janela sem barra de título | Move a janela (o app faz o arrasto manual) |
| `Alt+F4` | Fecha o app (funciona também sem moldura) |

O menu **Tamanho:** aplica presets de escala (25%, 50%, 75%, 100%, 125%, 150%,
200%, 300% e 400%) mantendo o canto superior esquerdo. A janela também pode ser
redimensionada livremente pelo canto, com um tamanho mínimo dinâmico.

Abrir o app de novo não cria uma segunda janela: a instância existente é
trazida para frente. O ícone da bandeja é restaurado automaticamente se o
Explorer reiniciar. No Windows 11, o ícone novo pode aparecer em "mostrar
ícones ocultos" — use as configurações da barra de tarefas para fixá-lo.

## Janela Opções

Acesse por **clique direito → Opções...**.

| Controle | Descrição |
| --- | --- |
| **Fonte do áudio** | Combobox com "Saída padrão" (padrão) e todos os endpoints ativos de saída (loopback) e entrada do Windows. Ao mudar, o driver de captura é resetado e reiniciado na fonte escolhida. |
| **Exibir barra de título** | Alterna a moldura do sistema e o botão na barra de tarefas. Fica desabilitado enquanto houver transparência (os dois modos não coexistem). |
| **Alternar para Vertical/Horizontal** | Inverte o layout e troca largura ↔ altura para preservar a área do medidor. |
| **Exibir pico** | Liga/desliga o LED de pico com hold. |
| **Sempre visível** | Mantém a janela acima das demais (ligado por padrão). |
| **Esconder ao passar o mouse** | Quando o cursor está sobre a janela, ela esvanece até ficar invisível e reaparece ao sair (transição de 200 ms). |
| **Iniciar com o Windows** | Cria/remove o valor `VULedMeter` em `HKCU\Software\Microsoft\Windows\CurrentVersion\Run`. |
| **Esquema de cores** | `Simples` usa uma cor única; `Verde/Amarelo/Vermelho` colore por posição (amarelo a partir de 70%, vermelho a partir de 85%). |
| **Escolher cor do LED...** | Abre o seletor de cores do Windows (disponível no esquema simples). |
| **Transparência do fundo** | Slider vertical de 0% (embaixo) a 100% (topo), aplicado em tempo real. Só o fundo fica transparente. |
| **Salvar** | Grava as preferências em `VULed.ini`. |

As preferências também são salvas automaticamente ao fechar o app e em algumas
ações imediatas (alternar a barra de título, soltar o slider de transparência e
marcar/desmarcar "Iniciar com o Windows").

> **Transparência e barra de título:** com transparência acima de 0% a janela
> passa a ser uma janela em camadas (`WS_EX_LAYERED` + `UpdateLayeredWindow`) e
> não desenha a moldura do sistema. Se você pedir a barra de título (pelo menu
> Opções ou com duplo clique), a transparência é desligada para que a moldura
> volte. Religá-la é só arrastar o slider novamente. Como não há barra de
> título, nesse modo o app também não aparece na barra de tarefas nem no
> Alt+Tab; o ícone da bandeja continua disponível.

## Preferências (VULed.ini)

O arquivo é criado ao lado do `.exe`, na seção `[VU]`:

```ini
[VU]
X=100
Y=100
W=300
H=75
Color=16770560
Style=H
Title=1
Peak=1
Scheme=0
Trans=0
Topmost=1
HideOnHover=0
Startup=0
AudioSource=
Scale=100
```

| Chave | Valores | Descrição |
| --- | --- | --- |
| `X`, `Y` | pixels | Posição da janela. |
| `W`, `H` | pixels | Tamanho da janela. |
| `Color` | `COLORREF` decimal | Cor do LED no esquema simples (padrão: ciano `RGB(0, 230, 255)`). |
| `Style` | `H` / `V` | Layout horizontal ou vertical. |
| `Title` | `0` / `1` | Barra de título. |
| `Peak` | `0` / `1` | LED de pico com hold. |
| `Scheme` | `0` / `1` | `0` = cor simples; `1` = faixas verde/amarelo/vermelho. |
| `Trans` | `0`..`100` | Transparência do fundo, em %. |
| `Topmost` | `0` / `1` | Sempre visível. |
| `HideOnHover` | `0` / `1` | Esconder ao passar o mouse (fade de 200 ms). |
| `Startup` | `0` / `1` | Iniciar com o Windows. |
| `AudioSource` | ID do endpoint | Fonte escolhida em "Fonte do áudio" (vazio = saída padrão do sistema). |
| `Scale` | `25`..`400` | Escala escolhida no menu Tamanho. |

`W`/`H` têm prioridade sobre `Scale` no carregamento (o redimensionamento já
resulta no tamanho salvo); `Scale` só é aplicado quando `W`/`H` não existem.

## Como compilar

O build oficial é feito por **cross-compile com MinGW-w64 a partir do Linux
(WSL)** e gera um binário estático para Windows x64.

### Requisitos

```sh
sudo apt install make g++-mingw-w64-x86-64
```

### Build

```sh
make          # compila src/**/*.cpp + src/res/app.rc -> output/VULed.exe
make clean    # apaga apenas os temporários de build/, preserva output/
```

O `Makefile` também verifica se `version.txt` e `src/app/version.h` estão em
sincronia e **aborta o build** se divergirem.

> A flag `-static` é obrigatória. Sem ela o `.exe` dependeria de
> `libstdc++-6.dll`, `libgcc_s_seh-1.dll` e `libwinpthread-1.dll`, que não
> existem em uma instalação padrão do Windows.

Para conferir que o executável só depende de DLLs do sistema:

```sh
x86_64-w64-mingw32-objdump -p output/VULed.exe | grep "DLL Name"
```

Build manual (equivalente ao `make`, útil para entender as etapas):

```sh
mkdir -p build
for f in $(find src -name '*.cpp'); do
  o="build/${f#src/}"; o="${o%.cpp}.o"
  mkdir -p "$(dirname "$o")"
  x86_64-w64-mingw32-g++ -O2 -std=c++17 -Wall -municode -mwindows -I src \
    -c "$f" -o "$o"
done
x86_64-w64-mingw32-windres -I src/res -O coff -o build/app.res src/res/app.rc
x86_64-w64-mingw32-g++ -static -municode -mwindows -o output/VULed.exe \
  $(find build -name '*.o') build/app.res \
  -lole32 -luuid -lgdi32 -luser32 -lcomdlg32 -lcomctl32 -ladvapi32 -lshell32
```

O ícone (`src/res/app.ico`, com 16/24/32/48/64/128 px) é embutido no
executável pelo `windres`; o Explorer e a barra de tarefas leem o recurso ICON,
não o arquivo `.ico`.

## Estrutura do projeto

Os fontes são organizados por responsabilidade, com includes relativos a
`src/` (o build passa `-I src`):

```text
src/
├── main.cpp                  # wWinMain: instância única, ícones, classes, loop de mensagens
├── app/
│   ├── ids.h                 # constantes, IDs de comando/controle, nomes de classe
│   ├── state.{h,cpp}         # estado compartilhado (preferências em memória, níveis, handles)
│   ├── version.h             # versão exibida em "Sobre..."
│   └── config.{h,cpp}        # VULed.ini (load/save) e autostart no registro
├── audio/
│   └── capture.{h,cpp}       # captura WASAPI loopback do dispositivo padrão
├── gfx/
│   └── render.{h,cpp}        # LEDs, rótulos, pico e modo camada (transparência)
├── ui/
│   ├── main_window.{h,cpp}   # janela principal: timer, pintura, arrasto, ações
│   ├── options_window.{h,cpp}# janela "Opções..." (controles criados em código, sem .rc)
│   ├── menu.{h,cpp}          # menu de contexto (janela e bandeja)
│   └── tray.{h,cpp}          # ícone da bandeja (Shell_NotifyIcon)
└── res/
    ├── app.rc                # recurso do ícone
    ├── app.ico               # ícone em 6 tamanhos
    └── resource.h            # IDI_APP
```

Também fazem parte do repositório:

- `output/VULed.exe` — binário compilado (portátil).
- `output/VULed.ini` — preferências persistidas (gerado em tempo de execução).
- `version.txt` — fonte da verdade da versão.
- `AGENTS.md` — convenções e detalhes de manutenção do código.
- `docs/en_us.md` e `docs/pt_br.md` — documentação completa em inglês e português.
- `docs/screenshots/` — capturas de tela usadas na documentação.

## Detalhes técnicos

- **Captura:** `IMMDeviceEnumerator` lista os endpoints ativos de render e
  captura; a fonte escolhida é aberta via `GetDevice` (ou o render padrão via
  `GetDefaultAudioEndpoint` quando a seleção é "Saída padrão"/vazia). Endpoints
  de render usam `AUDCLNT_STREAMFLAGS_LOOPBACK` (o que a saída está tocando);
  endpoints de entrada são abertos sem loopback. `IAudioClient` em modo
  compartilhado → `IAudioCaptureClient`. Formatos float de 32 bits e PCM de
  16 bits são suportados; com mais de dois canais, são usados os dois
  primeiros. Em arquivo mono, o mesmo nível alimenta L e R. Trocar a fonte
  nas Opções chama `Shutdown()` + `Init()` na hora; se o endpoint salvo sumir,
  a captura volta para a saída padrão.
- **Taxa de atualização:** `SetTimer` de 10 ms. Na prática o scheduler do
  Windows entrega perto de 15,6 ms com a granularidade padrão — suficiente para
  a resposta visual.
- **Escala e decaimento:** o pico do buffer é convertido para dB e mapeado
  linearmente de −60 dB a 0 dB em 26 LEDs. O ataque é instantâneo e o
  decaimento é multiplicativo por tick (`RELEASE = 0.97`, cerca de −17 dB/s).
- **Pico:** acompanha o nível exibido (não o pico cru do buffer, que em música
  comprimida ficaria colado no topo), segura ~0,7 s (`PEAK_HOLD_TICKS`) e cai a
  `0.95` por tick até alcançar a barra.
- **Desenho:** GDI puro com double buffering (`WM_PAINT` desenha em DC de
  memória e faz um único `BitBlt`). O timer só invalida quando algo muda, para
  evitar repintura contínua e flicker.
- **Transparência:** DIB de 32 bits + `GdiFlush()` + `UpdateLayeredWindow` com
  alpha por pixel. O fundo recebe o alpha solicitado (mínimo 1, para a janela
  continuar clicável/arrastável); LEDs e texto ficam opacos.
- **Esconder ao passar o mouse:** com a transparência do fundo desligada, a
  janela usa `WS_EX_LAYERED` + `SetLayeredWindowAttributes` para esvair a janela
  inteira mantendo a moldura normal. Com transparência ligada, o `RenderLayered`
  multiplica os alphas pela opacidade animada e pré-multiplica o RGB. O fade de
  200 ms roda no timer de 10 ms com ease-in-out; alpha mínimo 1 evita a janela
  virar click-through e ficar piscando sob o cursor.
- **Barra de tarefas:** o estilo estendido acompanha a moldura efetiva —
  `WS_EX_APPWINDOW` com barra de título e `WS_EX_TOOLWINDOW` sem ela. A troca é
  aplicada com `SWP_FRAMECHANGED` e `ITaskbarList::AddTab/DeleteTab`, o que
  atualiza o botão na hora inclusive ao sair do modo transparente. Como
  `WS_EX_TOOLWINDOW` também tira a janela do Alt+Tab, o ícone da bandeja é o
  acesso garantido nesse estado.
- **Recuperação de áudio:** se o dispositivo padrão for removido/trocado
  (`AUDCLNT_E_DEVICE_INVALIDATED`), a captura é encerrada e reiniciada
  automaticamente a cada ~1 s.
- **Persistência:** `GetPrivateProfileStringW`/`WritePrivateProfileStringW`
  sobre o `VULed.ini` ao lado do `.exe`; autostart via `HKCU\...\Run`.
- **Build estático:** `-static` garante que apenas DLLs do sistema apareçam na
  tabela de importação (`kernel32`, `user32`, `gdi32`, `ole32`, `comdlg32`,
  `comctl32`, `advapi32`, `shell32`, `msvcrt`).

## Solução de problemas

**As barras ficam sempre zeradas.**
Verifique se há áudio tocando e se o dispositivo de saída padrão é o correto.
O loopback só recebe dados durante a reprodução. Mutar o dispositivo **não**
silencia o loopback: o tap acontece antes do controle de volume/mudo.

**As preferências não são salvas.**
O app grava `VULed.ini` na mesma pasta do executável. Se ele estiver em
`C:\Program Files` ou outra pasta protegida, mova-o para uma pasta com
permissão de escrita.

**O Windows avisa que o aplicativo não é reconhecido.**
O `.exe` não é assinado digitalmente. Use "Mais informações → Executar assim
mesmo" ou compile o binário você mesmo.

**O ícone não aparece na bandeja no Windows 11.**
Ícones novos podem ficar no menu de ícones ocultos. Fixe-o nas configurações
da barra de tarefas; não há como forçar isso por código.

**Quero desfazer "Iniciar com o Windows".**
Desmarque a opção na janela Opções ou apague o valor `VULedMeter` em
`HKCU\Software\Microsoft\Windows\CurrentVersion\Run` pelo Editor do Registro.

**A janela some quando passo o mouse por cima.**
É a opção **Esconder ao passar o mouse**. Desmarque-a na janela Opções (ou
coloque `HideOnHover=0` no `VULed.ini`).

## Versionamento

A versão atual é **1.9.0**. O projeto usa versionamento semântico simples:

- `Z` (patch): correções e alterações que mudam o binário.
- `Y` (minor): novos comportamentos, como itens de menu ou recursos.
- `X` (major): mudanças grandes/incompatíveis.

`version.txt` é a fonte da verdade e `src/app/version.h` é o valor compilado
(exibido em **Sobre...**). Os dois precisam estar iguais, ou o build falha.

## Créditos e licença

Desenvolvido por **Adrian Barbosa** — [adrian.barbosa@gmail.com](mailto:adrian.barbosa@gmail.com).

© 2026 Adrian Barbosa. **Copyleft**: mantenha os créditos e preserve a mesma
liberdade nas versões derivadas. Consulte o autor para uso comercial ou para
dúvidas sobre licenciamento.

---

Se este projeto foi útil, deixe uma estrela ⭐ no repositório.
