## VU LED Meter 1.9.0

[English](release-v1.9.0-en_us.md) · **Português**

Adiciona o seletor **Fonte do áudio** na janela Opções: captura da saída padrão
(loopback) ou de qualquer saída/entrada ativa do Windows.

### Mudanças

- Novo combobox **Fonte do áudio** como primeira opção da janela Opções:
  - **Saída padrão** (padrão) — WASAPI loopback do dispositivo de reprodução
    padrão.
  - **Saída: &lt;nome&gt;** — loopback de um dispositivo de reprodução específico.
  - **Entrada: &lt;nome&gt;** — captura de microfone/dispositivo de entrada.
- Ao mudar a seleção, o cliente de captura é resetado e reiniciado na hora no
  endpoint escolhido.
- A escolha é persistida como `AudioSource` no `VULed.ini` (ID do endpoint;
  vazio = saída padrão). Se o endpoint salvo não existir mais, a captura volta
  para a saída padrão.
- O layout da janela Opções foi ajustado para o novo controle.
- Documentação atualizada em português e inglês (`README.md`,
  `docs/pt_br.md`, `docs/en_us.md`).

### Download

- **VULed.exe** (Windows 10/11, 64 bits) — anexado abaixo.
- SHA-256: `f4ca1877c38ca8539167db5be1b2aabac945a5a152a478e6df3a97cf9370b41f`

O executável não é assinado digitalmente; na primeira execução o SmartScreen
pode pedir **Mais informações → Executar assim mesmo**.

### Observações

- O WASAPI loopback só entrega dados quando há áudio tocando no dispositivo de
  saída selecionado; com silêncio, as barras ficam zeradas (comportamento
  esperado).
- Dispositivos de entrada capturam áudio ao vivo, então as barras reagem ao
  nível do microfone/line-in.
- Documentação completa: [README](https://github.com/adrianrb/VU-LED-Windows#readme)
  · [Português](https://github.com/adrianrb/VU-LED-Windows/blob/main/docs/pt_br.md).
