#include <Arduino.h>

int j = 0;

/*Cria um identificador de Mutex*/
SemaphoreHandle_t xMutex;
 
void setup() 
{ 
  Serial.begin(115200);
  delay(1000);
 
  Serial.println("Iniciando pra executar as funcoes.."); 

  //criando o MUTEX
  xMutex = xSemaphoreCreateMutex(); // MUTEX = Mutual Exclusion: roda uma tarefa
                                    // e só qdo. ela termina libera flag para outra fnção pode utilizar

  //Criando as 4 tarefas
  xTaskCreatePinnedToCore
    (
      &Tarefa1,        /* Tarefa ou Função  */
      "Tarefa1",      /* Nome da Tarefa ou Função  */
      10000,          /* Tamanho da Pilha  */
      NULL,           /* Parâmetro de Entrada  */
      1,              /* Prioridade da Tarefa  */
      NULL,           /* Identificador da Tarefa  */
      1               /* Núcleo onde será executada a função. */
    );

                       // "Tarefa1": Por si só já é o nome da função, e em C/C++, o nome de uma função 
    // é automaticamente convertido para um ponteiro para a função. Ou seja:
    // xTaskCreatePinnedToCore(Tarefa1, "Tarefa1", ...); // ok
    // xTaskCreatePinnedToCore(&Tarefa1, "Tarefa1", ...); // também ok
    // *******  Então por que usar o &?  ************************************
    // Usar &Tarefa1 é mais explícito — você está dizendo literalmente:
    // "Estou passando o endereço da função Tarefa1."
    // Não muda o funcionamento, mas pode ajudar na legibilidade, 
    // especialmente pra quem está começando e quer lembrar que aquilo é um ponteiro de função.

  xTaskCreatePinnedToCore
    (
      &Tarefa2,        /* Tarefa ou Função  */
      "Tarefa2",      /* Nome da Tarefa ou Função  */
      10000,          /* Tamanho da Pilha  */
      NULL,           /* Parâmetro de Entrada  */
      1,              /* Prioridade da Tarefa  */
      NULL,           /* Identificador da Tarefa  */
      1               /* Núcleo onde será executada a função. */
    );

  xTaskCreatePinnedToCore
    (
      &Tarefa3,        /* Tarefa ou Função  */
      "Tarefa3",      /* Nome da Tarefa ou Função  */
      10000,          /* Tamanho da Pilha  */
      NULL,           /* Parâmetro de Entrada  */
      1,              /* Prioridade da Tarefa  */
      NULL,           /* Identificador da Tarefa  */
      1               /* Núcleo onde será executada a função. */
    );

      xTaskCreatePinnedToCore
    (
      &Tarefa4,        /* Tarefa ou Função  */
      "Tarefa4",      /* Nome da Tarefa ou Função  */
      10000,          /* Tamanho da Pilha  */
      NULL,           /* Parâmetro de Entrada  */
      1,              /* Prioridade da Tarefa  */
      NULL,           /* Identificador da Tarefa  */
      1               /* Núcleo onde será executada a função. */
    );
    
}
 
void loop() 
{
  j++;
  delay(1500);
  Serial.print("Loop Funcionando: ");
  Serial.println(j);
}
        
void Tarefa1( void * parametro )
{ 
  while(1)
  {
    if(xMutex!= NULL) // aqui: se o flag está disponível diferente de nulo, a tarefa pode ridar.
                      // se a flag estiver indisponível, espera um tempo: vTaskDelay() para tentar novamente.
    {
      if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE)  
      // xSemaphoreTake(...): Essa função tenta "pegar" (ou bloquear) um semáforo — 
      // no caso, um mutex (geralmente criado com xSemaphoreCreateMutex()).
      // ***************************************************
      // portMAX_DELAY: Diz à função para esperar indefinidamente até que o mutex esteja disponível.
      // Em outras palavras: "Fica bloqueado aqui até alguém liberar o mutex".
      // ****************************************************
      // == pdTRUE: A função retorna pdTRUE se conseguiu pegar o mutex com sucesso, 
      //ou pdFALSE se deu erro ou timeout (o que não vai acontecer com portMAX_DELAY, 
      //a menos que o mutex tenha sido deletado).
      {
        Serial.println("-----------------");
        Serial.println("Terefa 1");
        Serial.println("-----------------");        
      }
      xSemaphoreGive(xMutex); // esse comando libera a flag para que outra tarefa possa acessar o processador
                              // se não inserir esse comando, o processador ficará preso nesta tarefa!
    }
    vTaskDelay(1000/portTICK_PERIOD_MS);
  }
}

void Tarefa2( void * parametro )
{ 
  while(1)
  {
    if(xMutex!= NULL)
    {
      if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE)
      {
        Serial.println("-----------------");
        Serial.println("Terefa 2");
        Serial.println("-----------------");        
      }
      xSemaphoreGive(xMutex);
    }
    vTaskDelay(1000/portTICK_PERIOD_MS);
  }
}

void Tarefa3( void * parametro )
{ 
  while(1)
  {
    if(xMutex!= NULL)
    {
      if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE)
      {
        Serial.println("-----------------");
        Serial.println("Terefa 3");
        Serial.println("-----------------");        
      }
      xSemaphoreGive(xMutex);
    }
    vTaskDelay(1000/portTICK_PERIOD_MS);
  }
}

void Tarefa4( void * parametro )
{ 
  while(1)
  {
    if(xMutex!= NULL)
    {
      if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE)
      {
        Serial.println("-----------------");
        Serial.println("Terefa 4");
        Serial.println("-----------------");        
      }
      xSemaphoreGive(xMutex);  // rode o código e veja o que acontece
                                 // depois descomente o comando xSemaphoreGive(xMutex); 
                                 // o que aconteceu?
    }
    vTaskDelay(1000/portTICK_PERIOD_MS);
  }
}