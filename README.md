# ARTEFLEX PRO — instalador Windows

Instalador e lançador de código aberto (MIT) para Windows x64. Cria atalhos no menu Iniciar e na Área de Trabalho do usuário e abre a aplicação web do ARTEFLEX PRO no navegador padrão. Não exige instalação de banco de dados local.

**Escopo da licença:** apenas o código e os arquivos deste instalador. O sistema de gestão remoto, seu código-fonte, banco de dados, clientes, credenciais, permissões e dados comerciais não fazem parte deste repositório. A URL pública de acesso ao serviço é visível no código; a gestão permanece protegida por autenticação e autorizações.

## Estado atual

- Licença: MIT.
- Programa: lançador/instalador per-user para Windows de 64 bits.
- Assinatura Authenticode: **ainda não concedida**. O binário anterior é experimental e não assinado.
- O formato do executável e as referências do build Linux foram validados; a instalação/desinstalação ainda precisam ser testadas em Windows real.
- A aprovação pelo SignPath Foundation não é automática e depende de seus critérios, manutenção, elegibilidade e avaliação de reputação do projeto. Não há afiliação nem certificado ativo.

## Uso e privacidade

O instalador cria uma pasta em `%LocalAppData%\Programs\ARTEFLEX PRO`, atalhos do usuário e uma entrada de desinstalação em HKCU. Ele não solicita senhas e não baixa dependências. Ao iniciar o programa, o navegador carrega o endereço HTTPS do ARTEFLEX PRO. A autenticação e o tratamento de dados são feitos pelo serviço web externo e regidos pelas regras de acesso desse serviço. A desinstalação local não exclui registros na nuvem.

Não desative as proteções do Windows para instalar uma versão não assinada. Enquanto a assinatura está pendente, a opção recomendada é acessar o serviço pelo navegador e usar a função nativa de instalação de sites como aplicativos do Microsoft Edge.

## Compilar

### Windows x64 (compilação recomendada para futuras versões)

1. Instale as ferramentas de compilação do Visual Studio com C/C++ para desktop e Windows SDK.
2. Abra o **x64 Native Tools Command Prompt for VS** na raiz deste repositório.
3. Execute `build-windows.cmd`.

A compilação usa apenas a API Win32 e bibliotecas do SDK. Não precisa de credenciais, chaves ou serviços de assinatura. O arquivo é gerado em `build\ARTEFLEX_PRO_Instalador_Windows_x64.exe`.

O fluxo automatizado do GitHub Actions em `.github/workflows/build.yml` compila o instalador em um runner Windows. Ele deverá ser testado na primeira publicação do repositório. A assinatura não está integrada.

### Linux x86-64 (build de referência)

Em um sistema com GCC, GNU binutils (com emulação i386pep) e Python 3, execute:

```sh
python3 tools/build-linux.py
```

Esse método executa uma compilação freestanding Win64, converte as referências ELF para COFF e usa bibliotecas de importação de APIs Win32 criadas localmente. As DLLs temporárias usadas para gerar as bibliotecas de importação **não são distribuídas**. O executável utiliza as DLLs nativas do Windows. O script verifica a estrutura PE, as referências relocadas, a URL e o ícone compilados.

## Verificações para futura assinatura

- Testar a instalação, abertura e remoção em Windows real.
- Publicar o código e os builds públicos deste instalador, separados da aplicação privada.
- Configurar responsáveis, MFA, revisão, política de privacidade e política de assinatura conforme o provedor.
- Solicitar análise à SignPath Foundation: https://signpath.org/
- Integrar assinatura somente se o projeto for aceito e após a configuração oficial do provedor.

## Code signing policy — estado pendente

As versões atuais não têm assinatura digital confiável. Não afirmamos que a SignPath Foundation aprovou ou assinou este projeto. Qualquer futura assinatura será vinculada ao código-fonte e ao build revisado; a política definitiva e os responsáveis serão definidos apenas após a aprovação do provedor.

## Licença

[MIT](LICENSE) — exclusivamente o instalador e seus arquivos deste repositório.
