import random

class Actividad:
  
    def __init__(self, id_act, inicio, fin):
        self.id = id_act
        self.inicio = inicio
        self.fin = fin
    
    def __repr__(self):
        return f"Actividad {self.id}: inicio={self.inicio}, fin={self.fin}"


def seleccion_actividades(actividades):
    
    actividades_ordenadas = sorted(actividades, key=lambda x: x.fin)
    
    print("\nConjunto de actividades seleccionadas (maximo numero sin traslape):")
    
    seleccionadas = []
    count = 0
    ultimo_fin = -1  # Menor que cualquier tiempo de inicio válido
    
    for actividad in actividades_ordenadas:
        if actividad.inicio >= ultimo_fin:
            # Actividad compatible, se selecciona
            print(f"Actividad original #{actividad.id}: inicio = {actividad.inicio}, fin = {actividad.fin}")
            seleccionadas.append(actividad)
            ultimo_fin = actividad.fin
            count += 1
    
    print(f"\nNumero total de actividades seleccionadas: {count}\n")
    
    return seleccionadas, count


def captura_manual(n):
    actividades = []
    
    print("\nIntroduce inicio y fin de cada actividad (ejemplo: 1 4):")
    
    for i in range(n):
        while True:
            try:
                entrada = input(f"Actividad {i+1} (inicio fin): ").strip().split()
                
                if len(entrada) != 2:
                    print("Error: Debe ingresar dos numeros (inicio y fin).")
                    continue
                
                inicio = int(entrada[0])
                fin = int(entrada[1])
                
                if fin < inicio:
                    print("El tiempo de fin debe ser >= inicio.")
                    continue
                
                actividades.append(Actividad(i + 1, inicio, fin))
                break
                
            except ValueError:
                print("Error: Por favor ingrese numeros validos.")
    
    return actividades


def generar_aleatorias(n):
    max_tiempo = 20      
    max_duracion = 6    
    
    print(f"\nGenerando {n} actividades aleatorias...")
    
    actividades = []
    
    for i in range(n):
        inicio = random.randint(0, max_tiempo - 1)
        duracion = random.randint(1, max_duracion)
        fin = inicio + duracion
        
        actividades.append(Actividad(i + 1, inicio, fin))
    
    print("\nActividades generadas (id, inicio, fin):")
    for actividad in actividades:
        print(f"Actividad {actividad.id:2d}: inicio = {actividad.inicio:2d}, fin = {actividad.fin:2d}")
    
    return actividades


def main():
    print(" " * 15 + "SELECCION DE ACTIVIDADES")
    
    while True:
        try:
            n = int(input("\nNumero de actividades: "))
            
            if n <= 0:
                print("Numero de actividades invalido.")
                continue
            
            break
            
        except ValueError:
            print("Error: Por favor ingrese un numero valido.")
    
    # Menú de opciones
    print("\n Ingresa los datos de manera:")
    print("1) Captura manual")
    print("2) Generar aleatoriamente")
    
    while True:
        try:
            opcion = int(input("Opcion: "))
            
            if opcion not in [1, 2]:
                print("Opcion no valida. Intente de nuevo.")
                continue
            
            break
            
        except ValueError:
            print("Error: Por favor ingrese un numero valido.")
    
    # Obtener actividades según la opción
    if opcion == 1:
        actividades = captura_manual(n)
    else:
        actividades = generar_aleatorias(n)
    
    # Aplicar algoritmo de selección de actividades
    seleccionadas, count = seleccion_actividades(actividades)


if __name__ == "__main__":
    main()