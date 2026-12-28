# Mesa Ivy Bridge — Vulkan e OpenGL na Intel HD Graphics 4000 no Linux

[English](README.md) · [Compatibilidade](#serve-para-mim) · [DXVK](#compatibilidade-com-dxvk-na-intel-hd-4000) · [Instalação](#instalar-no-arch-linux) · [Diagnóstico](docs/TROUBLESHOOTING.pt-BR.md) · [Recuperação](#voltar-atrás)

Com estes 44 patches para o [Mesa](https://mesa3d.org/) 26.3.2, o HasVK anuncia Vulkan 1.3 e o Crocus anuncia OpenGL 4.6 na HD 4000 testada. O pacote do Arch Linux instala as bibliotecas ao lado das originais e pode mudar o driver padrão do sistema.

> **Prévia experimental v26.3.2.44-3.** Sem certificação da Khronos. Há risco de imagem incorreta e travamento. O teste de inicialização antes da tela de login não foi validado com esses pacotes. Leia os [riscos de segurança](SECURITY.md) e guarde as [instruções para tela preta](#voltar-atrás) antes de instalar.

## Versões anunciadas na HD 4000

| API | Mesa 26.3.2 no Ivy Bridge | com estes patches |
|---|---|---|
| OpenGL | 4.2 | 4.6 |
| OpenGL ES | 3.0 | 3.2 |
| Vulkan | 1.2 | 1.3 |

Consulte os [testes que falham](docs/CAPABILITIES.md#known-failures). Quase tudo o que o chip não faz é feito
pelo driver ou por código extra nos shaders, não por hardware novo.

**Os drivers são trabalho do Mesa**, escrito pelos desenvolvedores dele ao longo de mais de quinze anos. Este projeto muda 50 arquivos em cima disso, não faz parte do Mesa e não foi
revisado por ele.

## Serve para mim?

```sh
lspci -nn | grep -iE 'vga|3d|display'
```

- **Testado** em uma HD 4000 GT2 de um Core i3-3227U com Arch Linux e kernel 7.3. A HD 2500 GT1 e os desktops Ivy Bridge não foram testados.
- **Não instale** se aparecer uma segunda GPU ou outra geração, como Haswell. O pacote só inclui drivers para Ivy Bridge. Se o Mesa da distribuição atende, mantenha-o.
- A verificação reconhece `8086:0152`, `8086:0156`, `8086:015a`, `8086:0162`, `8086:0166` e `8086:016a`. O identificador confirma a família, não o resultado dos testes.

## Compatibilidade com DXVK na Intel HD 4000

Os testes de Direct3D 9 e 11 passaram com DXVK 2.6.2, 2.7.1 e 3.2.1 em 32 e 64 bits. O driver anuncia ao DXVK um suporte parcial a `descriptorIndexing` como se fosse completo, o que viola a especificação. Isso não garante a imagem correta em jogos comerciais. VKD3D-Proton (Direct3D 12) não funciona.

O Blender 5.3.1 renderizou com OpenGL e Vulkan nos [testes publicados](docs/CAPABILITIES.md#programs). Se o DXVK ainda recusar a GPU, [confira o driver e a arquitetura do aplicativo](docs/TROUBLESHOOTING.pt-BR.md#dxvk-e-aplicativos-de-32-bits).

As atualizações de segurança do Mesa oficial não chegam automaticamente a esta série. A memória gráfica compartilhada não isola programas não confiáveis.

## Instalar no Arch Linux

Os pacotes passaram em testes de desenho de 64 e 32 bits num contêiner com acesso à HD 4000 real. O [relato dos testes](docs/TESTING.md#the-files-that-github-builds) não comprova que a recuperação funcionará durante o boot. Salve o trabalho e use uma máquina de teste.

Na [prévia v26.3.2.44-3](https://github.com/LEIQUIze/mesa-ivybridge/releases/tag/v26.3.2.44-3), baixe `SHA256SUMS` e o pacote de 64 bits abaixo em uma pasta vazia. Para aplicativos de 32 bits, habilite [multilib](https://wiki.archlinux.org/title/Official_repositories#multilib) e baixe também o pacote `lib32` antes da verificação. Confirme `OK` para **cada** pacote que vai instalar.

```sh
sha256sum -c SHA256SUMS --ignore-missing
```

Escolha **um** comando conforme os pacotes verificados.

Somente 64 bits

```sh
sudo pacman -U mesa-ivybridge-26.3.2.44-3-x86_64.pkg.tar.zst
```

64 e 32 bits juntos

```sh
sudo pacman -U mesa-ivybridge-26.3.2.44-3-x86_64.pkg.tar.zst lib32-mesa-ivybridge-26.3.2.44-3-x86_64.pkg.tar.zst
```

O instalador tenta priorizar o driver modificado após verificar o hardware e testar o desenho. Saia da sessão e entre novamente.

| Comando | O que mostra |
|---|---|
| `ivb-driver status` | A seleção do sistema e a preferência salva. Elas podem divergir. |
| `ivb-driver test` | Se o driver modificado consegue desenhar, mesmo com o original ativo. |

Confira [como interpretar as saídas](docs/TROUBLESHOOTING.pt-BR.md#qual-driver-está-ativo) antes de abrir o aplicativo.

## Voltar atrás

Se a imagem estiver errada, volte ao driver original. A mudança vale para novos processos. Reinicie a sessão gráfica e confira `ivb-driver status`.

| Para | Rode |
|---|---|
| voltar ao driver oficial | `sudo ivb-driver original` |
| comparar só um aplicativo com o original | `ivb-driver with-original programa` |
| usar de novo o modificado | `sudo ivb-driver patched` |
| desinstalar | `sudo pacman -R mesa-ivybridge`, ou `sudo pacman -R lib32-mesa-ivybridge mesa-ivybridge` se instalou os dois |

**Tela preta ao ligar?** Reinicie e, no menu de inicialização, aperte `e` na opção que você usa. Depois acrescente ` ivb.driver=original`:

- no GRUB, ao fim da linha que começa com `linux`, e aperte Ctrl+X;
- no systemd-boot, ao fim da única linha mostrada, e aperte Enter.

Vale só para aquela vez. Quando entrar, rode `sudo ivb-driver original`.

Para outras distribuições, consulte a [compilação isolada](docs/BUILDING.md). Confira as [falhas conhecidas](docs/CAPABILITIES.md) e os [testes dos pacotes](docs/TESTING.md).

Se o erro só ocorrer com estes patches, siga o [guia de relato](docs/TROUBLESHOOTING.pt-BR.md#relatar-uma-falha). Consulte o [histórico](CHANGELOG.md) e a [política de segurança](SECURITY.md).

Licenças: MIT para os patches e GPL-3.0-or-later para as ferramentas ([LICENSE.md](LICENSE.md)). O projeto é feito
com ajuda de IA, como explica [AUTHORS.md](AUTHORS.md).
