# RUÍDO · Central (site)

Versão organizada e legível do site que o agente do Netlify gerou: HTML, CSS e JS puros, sem build.

| Arquivo | O que tem |
|---|---|
| `index.html` | todas as telas: Início, Entrar, Editor, Ver mapa, Para o console |
| `css/estilo.css` | o visual (preto, sangue e ferrugem; fontes Press Start 2P, VT323, Share Tech Mono) |
| `js/config.js` | URL do Supabase e a chave **pública** (publishable) |
| `js/mapa.js` | tipos de sala, regras do mapa (iguais às do `amp.ino`), gerador aleatório e desenho da grade |
| `js/app.js` | telas, login e leitura/gravação na tabela `mapas` |

Publicar: no Netlify, **Deploys → arraste esta pasta `site`** para a área de upload. Não precisa de `npm` nem de build.
Login: o usuário é criado no Supabase em **Authentication → Users → Add user**.
