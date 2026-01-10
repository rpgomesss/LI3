#set page(margin: 3cm)
#set text(font: "Arial", size: 11pt)
#set par(first-line-indent: 2em, spacing: 2em, justify: true, leading: 1em)
#set align(center)
#set heading(numbering: "1.")
#show heading.where(level: 1): it => [
  #set text(size: 18pt, weight: "bold")
  #v(1.5em)
  #it
  #v(1em)
]
#show heading.where(level: 2): it => [
  #set text(size: 16pt, weight: "bold")
  #v(1.2em)
  #it
  #v(0.8em)
]
#show heading.where(level: 3): it => [
  #set text(size: 14pt, weight: "semibold")
  #v(1em)
  #it
  #v(0.6em)
]

// capa

#v(2cm)
#image("images/eeum.png", width: 5cm)
#v(2cm)

#text(size: 20pt, weight: "bold")[
    Projeto de Laboratórios de Informática III
]

#text(size: 15pt, weight: "semibold")[
    Relatório da Fase 2 -- Grupo 23
]
#v(3cm)
#text(size: 15pt)[
    Gabriel Lima de Faria (A111532) \
    Ricardo Machado Rodrigues (A111225) \
    Rui Pedro Ferreira de Jesus Gomes (A111273) \
]
#v(5cm)
#text(size: 11pt)[
    Licenciatura em Engenharia Informática \ 
    Universidade do Minho \
    2025/2026
]

#set align(left)

// índice

#pagebreak()
#outline(title: "Índice", depth: 2)

// secções

#pagebreak()
#set page(numbering: "1")
#counter(page).update(1)


#include "sections/introducao.typ"
#pagebreak()
#include "sections/sistema.typ"
#pagebreak()
#include "sections/discussao.typ"
#pagebreak()
#include "sections/conclusao.typ"
