# mesa-ivybridge

[English](README.md) (página principal e mais atualizada) · **[Baixar](https://github.com/LEIQUIze/mesa-ivybridge/releases)** · [Relatar um problema](https://github.com/LEIQUIze/mesa-ivybridge/issues/new/choose) (pode ser em português)

44 patches para o [Mesa](https://www.mesa3d.org/) 26.3.2 que aproximam os drivers de OpenGL e Vulkan dos gráficos **Intel Ivy Bridge** (HD 2500 e HD 4000, de 2012) do que os
programas atuais esperam, e um pacote que instala o resultado **ao lado** do Mesa da sua distribuição, sem mexer nele.

| | Mesa 26.3.2 no Ivy Bridge | com estes patches |
|---|---|---|
| OpenGL | 4.2 | 4.6 |
| OpenGL ES | 3.0 | 3.2 |
| Vulkan | 1.2 | 1.3 |

**São as versões que o driver anuncia, não uma certificação.** A Khronos não certificou nada, e há [testes que falham](docs/CAPABILITIES.md). Quase tudo o que o chip não faz é feito
pelo driver ou por código extra nos shaders, não por hardware novo.

**Os drivers são trabalho do Mesa**, escrito pelos desenvolvedores dele ao longo de mais de quinze anos. Este projeto muda 50 arquivos em cima disso, não faz parte do Mesa e não foi
revisado por ele.

## Serve para mim?

- Só para Ivy Bridge. Confira com `lspci -nn | grep -iE 'vga|3d|display'`: deve aparecer um destes, e nenhuma outra placa: `[8086:0152]`, `[8086:0156]`, `[8086:015a]`, `[8086:0162]`,
  `[8086:0166]` ou `[8086:016a]`.
- Se o computador tem uma segunda placa de vídeo (AMD ou NVIDIA), **não instale**.
- Foi testado em um único computador, com HD 4000. Se o Mesa que você tem já atende, fique com ele.

## Instalar no Arch Linux

**Nenhum computador iniciou com este pacote ainda.** Ele instala e desenha em um HD 4000 de verdade, em 64 e 32 bits, e os drivers dentro dele não são novos: quando o
GitHub o construiu, em 25 de dezembro, as bibliotecas saíram, byte a byte, iguais às que usamos em um HD 4000 desde o dia anterior. O que falta provar é o que acontece ao
ligar: o teste antes da tela de login. Leia antes como voltar atrás.

Baixe `mesa-ivybridge-…-x86_64.pkg.tar.zst` e o `SHA256SUMS` da [versão mais recente](https://github.com/LEIQUIze/mesa-ivybridge/releases):

```sh
sha256sum -c SHA256SUMS --ignore-missing
sudo pacman -U mesa-ivybridge-*.pkg.tar.zst
```

**Se você usa programas de 32 bits** (a Steam e a maioria dos jogos no Wine), baixe também `lib32-mesa-ivybridge-…-x86_64.pkg.tar.zst`. Ele precisa do repositório
[multilib](https://wiki.archlinux.org/title/Official_repositories#multilib), que você já tem se a Steam está instalada. Instale os dois juntos:

```sh
sudo pacman -U mesa-ivybridge-*.pkg.tar.zst lib32-mesa-ivybridge-*.pkg.tar.zst
```

Saia da sessão, entre de novo e rode `ivb-driver status` e `ivb-driver test`.

## Voltar atrás

| Para | Rode |
|---|---|
| voltar ao driver oficial | `sudo ivb-driver original` |
| usar de novo o modificado | `sudo ivb-driver patched` |
| desinstalar | `sudo pacman -R mesa-ivybridge`, ou `sudo pacman -R lib32-mesa-ivybridge mesa-ivybridge` se instalou os dois |

**Tela preta ao ligar?** Reinicie e, no menu de inicialização, aperte `e` na opção que você usa. Depois acrescente ` ivb.driver=original`:

- no GRUB, ao fim da linha que começa com `linux`, e aperte Ctrl+X;
- no systemd-boot, ao fim da única linha mostrada, e aperte Enter.

Vale só para aquela vez. Quando entrar, rode `sudo ivb-driver original`.

Problemas com este driver devem ser relatados **aqui**, não ao Mesa. Licenças: MIT para os patches e GPL-3.0-or-later para as ferramentas ([LICENSE.md](LICENSE.md)). O projeto é feito
com ajuda de IA, como explica [AUTHORS.md](AUTHORS.md).
