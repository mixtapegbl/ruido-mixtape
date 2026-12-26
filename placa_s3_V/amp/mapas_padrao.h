// ============================================================================
// RUÍDO · AMP — mapas de reserva (iguais aos de cartao_sd/mapas)
// O jogo usa os do cartão. Estes só entram se o arquivo não estiver lá.
// ============================================================================
#pragma once

const char MAPA_1[] PROGMEM = R"json({"area":1,"nome":"Fabrica","inicio":0,"salas":[
{"id":0,"x":2,"y":4,"tipo":"inicio","nome":"Linha de montagem","texto":"Esteira parada","saidas":{"n":1}},
{"id":1,"x":2,"y":3,"tipo":"vazio","nome":"Corredor de graxa","texto":"Cheiro de oleo","saidas":{"s":0,"o":2,"l":3,"n":5}},
{"id":2,"x":1,"y":3,"tipo":"inimigo","nome":"Deposito","texto":"Algo roi os fios","inimigo":"rato_fio","saidas":{"l":1,"n":4}},
{"id":3,"x":3,"y":3,"tipo":"bau","nome":"Almoxarifado","texto":"Um bau velho","saidas":{"o":1}},
{"id":4,"x":1,"y":2,"tipo":"altar","nome":"Capela do turno","texto":"Altar de sucata","saidas":{"s":2,"n":6}},
{"id":5,"x":2,"y":2,"tipo":"porta","nome":"Portao de carga","texto":"Portao aberto","tranca":true,"saidas":{"s":1,"n":7}},
{"id":6,"x":1,"y":1,"tipo":"chave","nome":"Vestiario","texto":"Armario aberto","saidas":{"s":4}},
{"id":7,"x":2,"y":1,"tipo":"inimigo","nome":"Esteira norte","texto":"Meta batida...","inimigo":"operario_oco","saidas":{"s":5,"n":8,"l":9}},
{"id":8,"x":2,"y":0,"tipo":"chefe","nome":"Sala da Esteira","texto":"ESTEIRA-MAE!","saidas":{"s":7}},
{"id":9,"x":3,"y":1,"tipo":"inimigo","nome":"Prensas","texto":"Um zumbido alto","inimigo":"drone_solda","saidas":{"o":7}}
]})json";

const char MAPA_2[] PROGMEM = R"json({"area":2,"nome":"Esgoto","inicio":0,"salas":[
{"id":0,"x":2,"y":4,"tipo":"inicio","nome":"Escada molhada","texto":"Luz la em cima","saidas":{"n":2,"l":4,"o":1}},
{"id":1,"x":1,"y":4,"tipo":"altar","nome":"Altar de canos","texto":"Agua limpa","saidas":{"l":0}},
{"id":2,"x":2,"y":3,"tipo":"vazio","nome":"Calha rachada","texto":"Rato te encara","saidas":{"s":0,"l":7,"o":3}},
{"id":3,"x":1,"y":3,"tipo":"inimigo","nome":"Canal escuro","texto":"Dentes no escuro","saidas":{"n":5,"l":2,"o":6},"inimigo":"sanguessuga_cobre"},
{"id":4,"x":3,"y":4,"tipo":"inimigo","nome":"Ninho de limo","texto":"A agua se mexe","saidas":{"o":0},"inimigo":"crocodilo_lata"},
{"id":5,"x":1,"y":2,"tipo":"bau","nome":"Mala boiando","texto":"Fecho oxidado","saidas":{"n":8,"s":3}},
{"id":6,"x":0,"y":3,"tipo":"inimigo","nome":"Fossa funda","texto":"Bolhas subindo","saidas":{"n":9,"l":3},"inimigo":"fungo_eco"},
{"id":7,"x":3,"y":3,"tipo":"altar","nome":"Fonte limpa","texto":"Velas acesas","saidas":{"o":2}},
{"id":8,"x":1,"y":1,"tipo":"porta","nome":"Grade enferrujada","texto":"Registro duro","saidas":{"n":10,"s":5},"tranca":true},
{"id":9,"x":0,"y":2,"tipo":"chave","nome":"Posto do zelador","texto":"Chave com limo","saidas":{"s":6}},
{"id":10,"x":1,"y":0,"tipo":"chefe","nome":"Boca do bueiro","texto":"Ela tem fome","saidas":{"s":8}}
]})json";

const char MAPA_3[] PROGMEM = R"json({"area":3,"nome":"Radio Abandonada","inicio":0,"salas":[
{"id":0,"x":2,"y":4,"tipo":"inicio","nome":"Porta dos fundos","texto":"Telefone tocando","saidas":{"n":2,"l":5,"o":1}},
{"id":1,"x":1,"y":4,"tipo":"vazio","nome":"Camarim","texto":"Fios no teto","saidas":{"l":0,"o":7}},
{"id":2,"x":2,"y":3,"tipo":"inimigo","nome":"Estudio B","texto":"Voz sem corpo","saidas":{"s":0,"l":4,"o":3},"inimigo":"locutor_fantasma"},
{"id":3,"x":1,"y":3,"tipo":"inimigo","nome":"Sala de edicao","texto":"Ele te escuta","saidas":{"n":8,"l":2},"inimigo":"fita_rebobinada"},
{"id":4,"x":3,"y":3,"tipo":"altar","nome":"Sala a prova de som","texto":"Silencio total","saidas":{"l":6,"o":2}},
{"id":5,"x":3,"y":4,"tipo":"inimigo","nome":"Estudio A","texto":"Alguem ao vivo","saidas":{"o":0},"inimigo":"ouvinte_sem_rosto"},
{"id":6,"x":4,"y":3,"tipo":"altar","nome":"Cabine muda","texto":"Silencio total","saidas":{"o":4}},
{"id":7,"x":0,"y":4,"tipo":"bau","nome":"Armario de vinis","texto":"Tranca simples","saidas":{"n":11,"l":1}},
{"id":8,"x":1,"y":2,"tipo":"vazio","nome":"Copa escura","texto":"Cartaz rasgado","saidas":{"n":9,"s":3,"l":10}},
{"id":9,"x":1,"y":1,"tipo":"porta","nome":"Porta com lacre","texto":"Grade fechada","saidas":{"n":12,"s":8},"tranca":true},
{"id":10,"x":2,"y":2,"tipo":"chave","nome":"Painel de chaves","texto":"Molho no gancho","saidas":{"o":8}},
{"id":11,"x":0,"y":3,"tipo":"inimigo","nome":"Cabine de locucao","texto":"Ele te escuta","saidas":{"s":7},"inimigo":"locutor_fantasma"},
{"id":12,"x":1,"y":0,"tipo":"chefe","nome":"No ar","texto":"SINAL FORTE","saidas":{"s":9}}
]})json";

const char MAPA_4[] PROGMEM = R"json({"area":4,"nome":"Catedral do Ruido","inicio":0,"salas":[
{"id":0,"x":4,"y":4,"tipo":"inicio","nome":"Portao lateral","texto":"Vitral no chao","saidas":{"o":1}},
{"id":1,"x":3,"y":4,"tipo":"inimigo","nome":"Sacristia","texto":"Alguem reza","saidas":{"n":2,"l":0,"o":3},"inimigo":"freira_metronomo"},
{"id":2,"x":3,"y":3,"tipo":"vazio","nome":"Claustro","texto":"Sino distante","saidas":{"n":11,"s":1,"l":4,"o":5}},
{"id":3,"x":2,"y":4,"tipo":"bau","nome":"Nicho escondido","texto":"Algo brilha","saidas":{"l":1,"o":9}},
{"id":4,"x":4,"y":3,"tipo":"altar","nome":"Vela sem fim","texto":"Luz azulada","saidas":{"o":2}},
{"id":5,"x":2,"y":3,"tipo":"inimigo","nome":"Capela lateral","texto":"Notas erradas","saidas":{"n":6,"l":2},"inimigo":"orgao_ossos"},
{"id":6,"x":2,"y":2,"tipo":"inimigo","nome":"Sala do orgao","texto":"Notas erradas","saidas":{"n":7,"s":5,"o":10},"inimigo":"sino_rachado"},
{"id":7,"x":2,"y":1,"tipo":"porta","nome":"Porta de ferro","texto":"Grade alta","saidas":{"n":12,"s":6,"o":8},"tranca":true},
{"id":8,"x":1,"y":1,"tipo":"chefe","nome":"Altar-mor","texto":"ELA TE OUVE","saidas":{"l":7}},
{"id":9,"x":1,"y":4,"tipo":"bau","nome":"Caixa de ofertas","texto":"Tampa pesada","saidas":{"l":3}},
{"id":10,"x":1,"y":2,"tipo":"chave","nome":"Gancho do sacristao","texto":"Chave do sino","saidas":{"l":6}},
{"id":11,"x":3,"y":2,"tipo":"inimigo","nome":"Campanario","texto":"O sino respira","saidas":{"s":2},"inimigo":"freira_metronomo"},
{"id":12,"x":2,"y":0,"tipo":"vazio","nome":"Sala dos livros","texto":"Sombra no vitral","saidas":{"s":7}}
]})json";

const char MAPA_5[] PROGMEM = R"json({"area":5,"nome":"Nucleo","inicio":0,"salas":[
{"id":0,"x":4,"y":4,"tipo":"inicio","nome":"Tunel de acesso","texto":"Chao tremendo","saidas":{"n":1,"o":2}},
{"id":1,"x":4,"y":3,"tipo":"bau","nome":"Armario blindado","texto":"Porta amassada","saidas":{"n":4,"s":0,"o":3}},
{"id":2,"x":3,"y":4,"tipo":"inimigo","nome":"Sala da mesa","texto":"Faca afiando","saidas":{"l":0},"inimigo":"cabo_serpente"},
{"id":3,"x":3,"y":3,"tipo":"inimigo","nome":"Forno de solda","texto":"Faca afiando","saidas":{"n":11,"l":1,"o":5},"inimigo":"guardiao_subwoofer"},
{"id":4,"x":4,"y":2,"tipo":"altar","nome":"Sala isolada","texto":"Ar respiravel","saidas":{"s":1}},
{"id":5,"x":2,"y":3,"tipo":"inimigo","nome":"Ninho de cabos","texto":"Grave no peito","saidas":{"n":7,"s":6,"l":3,"o":8},"inimigo":"mixer_carniceiro"},
{"id":6,"x":2,"y":4,"tipo":"chave","nome":"Posto da guarda","texto":"Cartao de acesso","saidas":{"n":5}},
{"id":7,"x":2,"y":2,"tipo":"vazio","nome":"Sala de fusiveis","texto":"Luz de brasa","saidas":{"s":5}},
{"id":8,"x":1,"y":3,"tipo":"porta","nome":"Comporta final","texto":"Aco grosso","saidas":{"n":9,"s":10,"l":5,"o":12},"tranca":true},
{"id":9,"x":1,"y":2,"tipo":"chefe","nome":"Grande Amplificador","texto":"ULTIMO COMPASSO","saidas":{"s":8}},
{"id":10,"x":1,"y":4,"tipo":"bau","nome":"Caixa de fusiveis","texto":"Cadeado quente","saidas":{"n":8}},
{"id":11,"x":3,"y":2,"tipo":"bau","nome":"Cofre do Maestro","texto":"Cadeado quente","saidas":{"s":3}},
{"id":12,"x":0,"y":3,"tipo":"inimigo","nome":"Camara de eco","texto":"Cabos vivos","saidas":{"l":8},"inimigo":"cabo_serpente"}
]})json";

const char* const MAPAS_PADRAO[] = { MAPA_1, MAPA_2, MAPA_3, MAPA_4, MAPA_5 };
