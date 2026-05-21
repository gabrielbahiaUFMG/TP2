import random

# Parâmetros para o estresse máximo
NUM_USUARIOS = 2000
NUM_TEMAS = 100
NUM_CONEXOES = 5000
NUM_CONSULTAS_P = 100

print("Gerando arquivo de estresse (Padrão VPL)...")

with open("estresse_real.in", "w") as f:
    # 1. Começa com a Lista (mais rápido para inserção em massa)
    f.write("A L\n")
    
    # 2. Insere os Temas (T Nome Tipo)
    tipos = ['A', 'P']
    for i in range(NUM_TEMAS):
        f.write(f"T Tema_{i} {random.choice(tipos)}\n")
        
    # 3. Insere os Usuários e seus temas de interesse (U Nome Idade t1 t2...)
    for i in range(NUM_USUARIOS):
        idade = random.randint(18, 60)
        qtd_temas = random.randint(1, 15) # Cada pessoa tem até 15 temas
        temas_escolhidos = random.sample(range(NUM_TEMAS), qtd_temas)
        temas_str = " ".join(map(str, temas_escolhidos))
        f.write(f"U User_{i} {idade} {temas_str}\n")
        
    # 4. Insere as conexões do Grafo Social (S u1 u2)
    for _ in range(NUM_CONEXOES):
        u1 = random.randint(0, NUM_USUARIOS - 1)
        u2 = random.randint(0, NUM_USUARIOS - 1)
        if u1 != u2:
            f.write(f"S {u1} {u2}\n")
            
    # 5. Testa a troca dinâmica e alocação de memória pesada
    f.write("A M\n")
    f.write("A L\n")
    
    # 6. Dispara as recomendações do Comando P
    for _ in range(NUM_CONSULTAS_P):
        u = random.randint(0, NUM_USUARIOS - 1)
        peso_prox = round(random.uniform(0.5, 2.0), 1)
        peso_afin = round(random.uniform(0.5, 2.0), 1)
        # Pede sempre o Top 10
        f.write(f"P {u} 10 {peso_prox} {peso_afin}\n")
        
print("Arquivo 'estresse_real.in' gerado com sucesso!")