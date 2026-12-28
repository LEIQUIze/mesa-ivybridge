# Intel HD 4000 no Linux — Vulkan, DXVK e recuperação do driver

[Visão geral](../README.pt-BR.md) · [English](TROUBLESHOOTING.md) · [Pacotes Arch](../README.pt-BR.md#instalar-no-arch-linux) · [Segurança](../SECURITY.md)

Para os [pacotes v26.3.2.44-3](https://github.com/LEIQUIze/mesa-ivybridge/releases/tag/v26.3.2.44-3). A compilação manual usa [outra forma de selecionar o driver](BUILDING.md). Salve o trabalho antes dos testes de desenho.

**Tela preta ou ambiente gráfico travado?** Comece pela [recuperação no boot](../README.pt-BR.md#voltar-atrás). Evite repetir um teste que travou o computador. Os testes publicados dos pacotes não incluíram a recuperação no boot.

## Qual driver está ativo?

Rode `ivb-driver status`. A primeira linha compara a seleção das bibliotecas com a preferência salva. O comando consulta o cache do carregador para EGL de 64 bits. Ele não identifica o que cada processo já carregou.

| Observação | Interpretação e próximo passo |
|---|---|
| `driver in use: original` e `saved choice: patched` | Leia o aviso e as linhas de cada biblioteca. Uma falha de inicialização ou uma opção temporária de boot pode manter o original ativo. Mantenha-o se o teste falhou. |
| `all in place` | As verificações batem com a preferência salva, que também pode ser `original`. |
| `NOT FOUND` ou `something is out of place` | Confira a arquitetura e a biblioteca afetadas. Um caminho absoluto no manifesto Vulkan ou EGL pode ignorar a seleção. Evite editar arquivos do sistema à mão. |
| `ivb-driver test` passou | O teste usa diretamente as bibliotecas modificadas. Ele não identifica o driver ativo na sessão nem comprova que um jogo funciona. |

Após uma mudança, reabra o aplicativo. Para o ambiente gráfico, saia e entre na sessão. Se disponíveis, use `vulkaninfo --summary` para Vulkan e `glxinfo -B` para OpenGL via GLX. Confira o dispositivo e procure `26.3.2-ivb44` no driver dos pacotes. Um renderizador por software não comprova aceleração na HD 4000.

## DXVK e aplicativos de 32 bits

Um teste Vulkan de 64 bits não valida um processo Wine de 32 bits. Confira as linhas de 32 bits em `ivb-driver status`. Sem `lib32-mesa-ivybridge`, programas de 32 bits usam as bibliotecas originais. Confira os [dois pacotes e o requisito de multilib](../README.pt-BR.md#instalar-no-arch-linux). O ambiente do Flatpak também pode diferir do sistema.

Se o DXVK ainda recusar o driver, compare a versão exata e a API com os [casos testados](CAPABILITIES.md#programs). O driver anuncia ao DXVK um recurso de indexação de descritores que só implementa em parte. A versão Vulkan 1.3 sozinha não garante compatibilidade. Direct3D 12 via VKD3D-Proton não funciona nesta versão.

## Geometria, cores ou texturas incorretas

Se for seguro, compare um aplicativo nativo confiável com `ivb-driver with-original program`. Substitua `program` pelo executável e mantenha a mesma cena e configuração. Veja as [falhas conhecidas](CAPABILITIES.md#known-failures). Não repita travamentos da GPU. Restaure o driver da distribuição com `sudo ivb-driver original` e consulte a [remoção](../README.pt-BR.md#voltar-atrás).

## Relatar uma falha

Se ocorrer apenas com os patches, [relate aqui](https://github.com/LEIQUIze/mesa-ivybridge/issues/new/choose). Inclua GPU, versão do pacote, arquitetura do aplicativo, API e resultado com o driver original. Remova caminhos e dados pessoais. Não anexe logs inteiros ou despejos de memória. Relate problemas de segurança [em privado](../SECURITY.md).
