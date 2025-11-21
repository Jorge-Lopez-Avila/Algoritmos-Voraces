def mochila_fraccionaria(capacidad, items):

    # Calcular valor por unidad de peso
    items_con_ratio = []
    for valor, peso, nombre in items:
        ratio = valor / peso
        items_con_ratio.append((valor, peso, nombre, ratio))
    
    # Ordenar por ratio de valor/peso (mayor a menor)
    items_ordenados = sorted(items_con_ratio, key=lambda x: x[3], reverse=True)
    
    capacidad_restante = capacidad
    valor_total = 0
    items_seleccionados = []
    
    print(f"\nCapacidad de la mochila: {capacidad} kg")
    print("\nArticulos disponibles (ordenados por valor/peso):")
    print(f"{'Nombre':<15} {'Valor':>8} {'Peso':>8} {'Ratio':>10}")
    print("-" * 50)
    
    for valor, peso, nombre, ratio in items_ordenados:
        print(f"{nombre:<15} ${valor:>7} {peso:>7} kg {ratio:>9.2f}")
    

    print("SELECCIÓN DE ARTICULOS:")

    for valor, peso, nombre, ratio in items_ordenados:
        if capacidad_restante >= peso:
            items_seleccionados.append((nombre, 1.0, peso, valor))
            valor_total += valor
            capacidad_restante -= peso
            print(f"{nombre:<15} - 100% ({peso} kg) - Valor: ${valor}")
        elif capacidad_restante > 0:
            # Tomar fracción del item
            fraccion = capacidad_restante / peso
            valor_fraccion = valor * fraccion
            items_seleccionados.append((nombre, fraccion, capacidad_restante, valor_fraccion))
            valor_total += valor_fraccion
            print(f"{nombre:<15} - {fraccion*100:.1f}% ({capacidad_restante:.2f} kg) - Valor: ${valor_fraccion:.2f}")
            capacidad_restante = 0
        
        if capacidad_restante == 0:
            break
    
    print("-" * 50)
    print(f"Valor total obtenido: ${valor_total:.2f}")
    print(f"Capacidad utilizada: {capacidad - capacidad_restante:.2f} kg")
    print()
    
    return valor_total, items_seleccionados


# Programa principal
import random
print("PROBLEMA DE LA MOCHILA FRACCIONARIA")


while True:
    try:
        print("\n¿Con cuántos artículos desea probar?")
        print("1. 10 artículos")
        print("2. 100 artículos")
        print("3. 1000 artículos")
        print("4. Cantidad personalizada")
        print("0. Salir")
        
        opcion = int(input("\nSeleccione una opción: "))
        
        if opcion == 0:
            print("\nSaliendo del programa...")
            break
        
        if opcion == 1:
            num_items = 10
        elif opcion == 2:
            num_items = 100
        elif opcion == 3:
            num_items = 1000
        elif opcion == 4:
            num_items = int(input("Ingrese el número de artículos: "))
            if num_items <= 0:
                print("Error: El número de artículos debe ser positivo.")
                continue
        else:
            print("Opción no válida. Intente de nuevo.")
            continue
        
        # Preguntar la capacidad de la mochila
        capacidad = int(input(f"Ingrese la capacidad de la mochila (kg): "))
        if capacidad <= 0:
            print("Error: La capacidad debe ser positiva.")
            continue
        
        print(f"\n{'=' * 60}")
        print(f"PRUEBA CON {num_items} ARTÍCULOS")
        print(f"{'=' * 60}")
        
        # Genera articulos de manera aleatoria
        random.seed(42)
        items = []
        for i in range(1, num_items + 1):
            valor = random.randint(50, 500)
            peso = random.randint(5, 50)
            items.append((valor, peso, f"Articulo {i}"))
        
        mochila_fraccionaria(capacidad, items)
        
        continuar = input("\n¿Desea probar con otra cantidad? (s/n): ").lower()
        if continuar != 's':
            print("\nSaliendo del programa")
            break
            
    except ValueError:
        print("Error: Por favor ingrese un número válido.")
    except Exception as e:
        print(f"Error: {e}")