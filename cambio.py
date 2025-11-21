def cambio_monedas(cantidad, monedas=[1, 5, 10, 25]):

    # Ordenar monedas de mayor a menor
    monedas_ordenadas = sorted(monedas, reverse=True)
    
    resultado = []
    total_monedas = 0
    
    print(f"\nCambio para: {cantidad} unidades")
    print(f"Monedas disponibles: {monedas}")
    print("-" * 40)
    
    for moneda in monedas_ordenadas:
        if cantidad >= moneda:
            num_monedas = cantidad // moneda
            cantidad = cantidad % moneda
            resultado.append((moneda, num_monedas))
            total_monedas += num_monedas
            print(f"Moneda de {moneda}: {num_monedas} moneda(s)")
    
    print("-" * 40)
    print(f"Total de monedas usadas: {total_monedas}")
    print(f"Desglose: {resultado}\n")
    
    return total_monedas, resultado


# Programa principal
print("PROBLEMA DEL CAMBIO DE MONEDAS")

while True:
    try:
        n = int(input("\nIngrese la cantidad N para hacer el cambio (0 para salir): "))
        
        if n == 0:
            print("\n¡Gracias por usar el programa!")
            break
        
        if n < 0:
            print("Error: Ingrese un número positivo.")
            continue
        
        cambio_monedas(n)
        
        # Preguntar si quiere probar con otro valor
        continuar = input("\n¿Desea probar con otro valor? (s/n): ").lower()
        if continuar != 's':
            print("\nSaliendo de el programa...")
            break
            
    except ValueError:
        print("Error: Por favor ingrese un número válido.")