CREATE DATABASE IF NOT EXISTS arthur
       CHARACTER SET utf8mb4
       COLLATE utf8mb4_unicode_ci;

USE arthur; 

CREATE TABLE IF NOT EXISTS mensagens (

     id         INT AUTO_INCREMENT PRIMARY KEY,       
     nome       VARCHAR(60)    NOT NULL,
     email      VARCHAR(120)   NOT NULL, 
     assunto    VARCHAR(20)    NOT NULL, 
     mensagem   TEXT           NOT NULL, 
     criada_em  DATETIME       NOT NULL 
                               DEFAULT CURRENT_TIMESTAMP    

);