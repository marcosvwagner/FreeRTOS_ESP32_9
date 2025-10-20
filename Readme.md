# Experimento 9a: Semáforo tipo MUTEX

9a.2) O que aconteceu? 
é criado 4 tarefas no mesmo nucleo que vao compartilhar um Mutex para garantir o funcionamento de todas, então cada uma bloquear o Mutex para si, imprime seu nome e libera o acesso ao Mutex. Inicialmente a tarefa 4 não libera o Mutex, fazendo as tarefas ficarem bloqueadas após ela acontecer, imprimindo apenas uma cada vez. Fazendo a tarefa 4 liberar o Mutex, se torna um loop das 4 tarefas imprimindo indefinidamente.

9a.3) Quais são os comandos novos inseridos nesta experiência? Explique o funcionamento de cada um deles.  

xSemaphoreCreateMutex(); Cria um mutex novo

xSemaphoreTake(xMutex, portMAX_DELAY); Tarefa tenta bloquear o mutex para si, caso não consiga, faz um delay até a nova tentativa.

xSemaphoreGive(xMutex); Libera o acesso do mutex