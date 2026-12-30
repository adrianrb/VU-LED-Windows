## VU LED Meter 1.8.0

[English](release-v1.8.0-en_us.md) · **Português**

Adiciona **Esconder ao passar o mouse** com transição suave de transparência
em **200 ms**.

### Mudanças

- Nova opção **Esconder ao passar o mouse** (abaixo de **Sempre visível** na
  janela Opções): com o cursor sobre o medidor, a janela esvanece até ficar
  invisível; ao sair, ela reaparece.
- A transição é animada em 200 ms (ease-in-out, 0% ↔ 100% de transparência) no
  timer de 10 ms já existente.
- Funciona nos dois modos de exibição: com a transparência do fundo desligada, a
  janela inteira esvanece via `SetLayeredWindowAttributes` (mantendo a moldura
  normal); com transparência ligada, o renderizador em camadas por pixel aplica
  o fade aos LEDs, texto e fundo juntos.
- Preferência persistida como `HideOnHover` no `VULed.ini` (padrão `0`).
- Documentação reorganizada em inglês (`docs/en_us.md`) e português
  (`docs/pt_br.md`).

### Download

- **VULed.exe** (Windows 10/11, 64 bits) — anexado abaixo.
- SHA-256: `71d10d4c29930988d91b0eae1d05b95b1e0510a3f64fd0a544d921af03b0338c`

O executável não é assinado digitalmente; na primeira execução o SmartScreen
pode pedir **Mais informações → Executar assim mesmo**.

### Observações

- O WASAPI loopback só entrega dados quando há áudio tocando no dispositivo
  padrão; com silêncio, as barras ficam zeradas (comportamento esperado).
- Sem barra de título, o ícone da bandeja é o acesso garantido ao menu.
- Documentação completa: [README](https://github.com/adrianrb/VU-LED-Windows#readme)
  · [Português](https://github.com/adrianrb/VU-LED-Windows/blob/main/docs/pt_br.md).
