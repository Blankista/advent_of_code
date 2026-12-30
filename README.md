Para compilar el día 1: g++ -o dia1 main.cpp y después Get-Content input.txt | .\dia1.exe

Para compilar el día 6: g++ -std=c++17 -O2 dia6.cpp -o dia6 y después .\dia6.exe

Para compilar el día 7: g++ -o dia7 dia_7.cpp y después Get-Content input.txt | .\dia7.exe 

Técnicas usadas: 
Para el día uno se ha usado una tabla hash, para de esa manera poder guardar cada uno de los valores en la tabla y si al recorrerla buscando un valor lo encuentras ya en la tabla sabes que se repite. A partir de ahí puedes contar cuantas veces se repite cada número, y puedes calcular cuales son los tres números más repetidos para después multiplicarlos. 
  
Para el día 6 se ha usado grafos debido a que los valores están conectados entre sí. Es decir, el enunciado nos dice que los valores están interconectados entre ellos y para ello se implementa un grafo. A su misma vez se usa una tabla hash para poder guardar todos lo valores y los nodos a los cuales está conectado. De esa manera se puede buscar cual es el nodo del medio. Para encontrar el nodo del medio se calculan las distancias de los grafos.
  
Para el día 7 se ha usado una mezcla entre una tabla hash y árboles. Por que así cada vez que aparecía un punto X se pudiese guardar en la tabla y de esa manera fuera más fácil de buscar (y si el input tiene varias líneas iguales no hace falta volver a calcularlo porque ya está guardado en la tabla hash), a la vez de que se ha usado una estructura de árbol para poder conectar los puntos de donde a donde van, es decir los hijos de un nodo dependen de donde viene el punto (si el punto esta entre otros dos tiene dos hijos, si el punto está a una distancia de otro solo tiene un hijo) de esa manera se puede buscar y calcular un camino para poder llegar a resolver el SHOVEL. 

Motivaciones:
Se han seleccionado los días 1, 6 y 7 debido a que se utilizan las diversas técnicas propuestas y además los participantes del grupo han sabido identificar y proponer una solución para cada día en especial. 

Dia 1: Vimos que se podría aplicar una tabla hash de manera sencilla y a partir de ahí contar cuantas veces aparece cada número. Pensamos que sería un ejercicio sencillo y fácil de entender para poder hacerlo sin problemas, eso nos motivó a solucionarlo.

Día 6: Vimos rápidamente que como las luces estaban conectadas entre sí se podían usar grafos. Entonces al tener pensada una posible solución de como poder resolver el problema nos vimos motivados a hacerlo. 

Día 7: El ejercicio se explico en clase y al entender perfectamente como funcionaba el ejercicio con los árboles pudimos buscar una forma de resolverlo y eso nos motivó a realizar este ejercicio.
