
-- PARTE 1 — DDL
-- 1.1
CREATE DATABASE clinica_bicho_saudavel
    CHARACTER SET utf8mb4;

USE clinica_bicho_saudavel;
CREATE TABLE clinica (
    id_clinica INT AUTO_INCREMENT PRIMARY KEY,
    nome       VARCHAR(100) NOT NULL UNIQUE,
    cidade     VARCHAR(80)  NOT NULL
);

CREATE TABLE veterinario (
    id_veterinario  INT AUTO_INCREMENT PRIMARY KEY,
    nome            VARCHAR(100) NOT NULL,
    especialidade   VARCHAR(80)  NULL,
    ano_formacao    SMALLINT     NULL
);

CREATE TABLE animal (
    id_animal       INT AUTO_INCREMENT PRIMARY KEY,
    nome            VARCHAR(80)   NOT NULL,
    especie         VARCHAR(50)   NOT NULL,
    ano_nascimento  SMALLINT      NOT NULL,
    peso_kg         DECIMAL(6,3)  NOT NULL,
    id_clinica      INT           NOT NULL,
    id_veterinario  INT           NOT NULL,
    CONSTRAINT fk_animal_clinica
        FOREIGN KEY (id_clinica) REFERENCES clinica (id_clinica),
    CONSTRAINT fk_animal_veterinario
        FOREIGN KEY (id_veterinario) REFERENCES veterinario (id_veterinario)
);

CREATE TABLE tutor (
    id_tutor  INT AUTO_INCREMENT PRIMARY KEY,
    nome      VARCHAR(100) NOT NULL,
    email     VARCHAR(120) NOT NULL UNIQUE,
    telefone  VARCHAR(20)  NULL,
    cidade    VARCHAR(80)  NOT NULL
);

CREATE TABLE consulta (
    id_consulta  INT AUTO_INCREMENT PRIMARY KEY,
    id_tutor     INT           NOT NULL,
    id_animal    INT           NOT NULL,
    data_consulta DATE         NOT NULL,
    qtd_sessoes  INT           NOT NULL DEFAULT 1,
    valor_sessao DECIMAL(8,2)  NOT NULL,
    CONSTRAINT fk_consulta_tutor
        FOREIGN KEY (id_tutor)  REFERENCES tutor (id_tutor),
    CONSTRAINT fk_consulta_animal
        FOREIGN KEY (id_animal) REFERENCES animal (id_animal)
);

-- 1.3
ALTER TABLE animal ADD COLUMN observacoes VARCHAR(200);

-- 1.4
ALTER TABLE animal MODIFY peso_kg DECIMAL(5,2) NOT NULL;

-- 1.5
ALTER TABLE animal ADD CONSTRAINT chk_animal_peso CHECK (peso_kg > 0);

-- 1.6
-- Explicação:
-- a tabela clinica manda uma chave estrangeira (id_clinica) para a tabela animal
-- o mysql exige que a tabela referenciada exista no momento que a criado a chave 
-- estrangeira
-- Ordem correta para DROP TABLE (inversa da dependência: filhas antes das pais):
--   1) consulta     (filha de tutor e animal)
--   2) animal       (filha de clinica e veterinario)
--   3) tutor
--   4) veterinario
--   5) clinica

-- PARTE 2 — DML
-- 2.1  (a clínica 5 ficará sem animais)
INSERT INTO clinica (nome, cidade) VALUES
('Bicho Saudável Centro',    'Belo Horizonte'),
('Bicho Saudável Savassi',   'Belo Horizonte'),
('Bicho Saudável Contagem',  'Contagem'),
('Bicho Saudável Betim',     'Betim'),
('Bicho Saudável Nova Lima', 'Nova Lima');

-- 2.2
INSERT INTO veterinario (nome, especialidade, ano_formacao) VALUES
('Carlos Mendes',    'Clínica geral', 2010),
('Paula Ribeiro',    'Felinos',       2014),
('Ricardo Alves',    'Ortopedia',     2008),
('Fernanda Lopes',   'Dermatologia',  2016),
('Marcos Teixeira',  'Animais exóticos', 2012);

-- 2.3
INSERT INTO animal (nome, especie, ano_nascimento, peso_kg, id_clinica, id_veterinario) VALUES
('Thor',   'Cão',     2019, 28.50, 1, 1),
('Mia',    'Gato',    2021,  4.20, 1, 2),
('Luna',   'Cão',     2022, 12.30, 2, 2),
('Mel',    'Cão',     2018, 22.00, 3, 3),
('Nina',   'Gato',    2020,  3.80, 3, 3),
('Bob',    'Cão',     2023,  8.50, 4, 4),
('Pipoca', 'Coelho',  2024,  1.80, 4, 5),
('Zeca',   'Cão',     2017, 35.00, 2, 1);

-- 2.4  (dois tutores com telefone nulo: João Pedro e Rafael)
INSERT INTO tutor (nome, email, telefone, cidade) VALUES
('Ana Paula Souza',  'ana.souza@email.com',      '31 99999-1111', 'Belo Horizonte'),
('João Pedro Lima',  'joao.lima@email.com',      NULL,            'Belo Horizonte'),
('Mariana Costa',    'mariana.costa@email.com',  '31 98888-2222', 'Contagem'),
('Rafael Martins',   'rafael.martins@email.com', NULL,            'Betim'),
('Beatriz Nunes',    'beatriz.nunes@email.com',  '31 97777-3333', 'Nova Lima'),
('Lucas Ferreira',   'lucas.ferreira@email.com', '31 96666-4444', 'Contagem');

-- 2.5  (o tutor 6, Lucas Ferreira, fica sem consultas)
INSERT INTO consulta (id_tutor, id_animal, data_consulta, qtd_sessoes, valor_sessao) VALUES
(1, 1, '2026-03-05', 2, 150.00),
(1, 2, '2026-03-20', 1, 120.00),
(2, 3, '2026-04-10', 3, 100.00),
(3, 4, '2026-04-22', 2, 200.00),
(3, 5, '2026-05-08', 1, 180.00),
(4, 6, '2026-05-19', 4,  90.00),
(5, 7, '2026-06-03', 1,  80.00),
(2, 8, '2026-06-25', 2, 250.00),
(4, 6, '2026-07-07', 2, 110.00),
(1, 1, '2026-07-15', 5, 130.00);

-- 2.6
UPDATE consulta c
JOIN animal a ON a.id_animal = c.id_animal
SET c.valor_sessao = ROUND(c.valor_sessao * 1.10, 2)
WHERE a.id_clinica = 3;

-- 2.7
UPDATE tutor
SET telefone = '31 95555-0000'
WHERE email = 'ana.souza@email.com';

-- 2.8  (este comando deve falhar)
INSERT INTO tutor (nome, email, telefone, cidade)
VALUES ('Tutor Duplicado', 'ana.souza@email.com', '31 90000-0000', 'Belo Horizonte');
-- Mensagem de erro retornada:
--   ERROR 1062 (23000): Duplicate entry 'ana.souza@email.com' for key 'tutor.email'
-- Motivo: a coluna email possui restrição UNIQUE; já existe um tutor com esse
-- e-mail, então o MySQL rejeita a inserção para garantir a unicidade.

-- 2.9  (este comando deve falhar)
INSERT INTO animal (nome, especie, ano_nascimento, peso_kg, id_clinica, id_veterinario)
VALUES ('Rex', 'Cão', 2022, 10.00, 99, 1);
-- Mensagem de erro retornada:
--   ERROR 1452 (23000): Cannot add or update a child row: a foreign key
--   constraint fails (`clinica_bicho_saudavel`.`animal`, CONSTRAINT
--   `fk_animal_clinica` FOREIGN KEY (`id_clinica`) REFERENCES `clinica` (`id_clinica`))
-- motivo: não existe clínica com id 99. A chave estrangeira exige que o valor de
-- animal.id_clinica exista em clinica.id_clinica (integridade referencial).


-- PARTE 3 — DQL
-- 3.1
SELECT nome, especie, ano_nascimento, peso_kg
FROM animal;

-- 3.2
SELECT nome, peso_kg AS `peso em kg`
FROM animal;

-- 3.3
SELECT * FROM animal
WHERE ano_nascimento >= 2020;

-- 3.4
SELECT * FROM animal
WHERE peso_kg BETWEEN 3 AND 25;

-- 3.5
SELECT * FROM animal
WHERE nome LIKE '%a';

-- 3.6
SELECT * FROM veterinario
WHERE nome LIKE '_a%';

-- 3.7
SELECT * FROM tutor
WHERE telefone IS NULL;

-- 3.8
SELECT DISTINCT cidade
FROM tutor;

-- 3.9
SELECT *
FROM consulta
ORDER BY valor_sessao DESC
LIMIT 3;

-- 3.10
SELECT
    COUNT(*)                         AS total_animais,
    ROUND(AVG(peso_kg), 2)           AS media_peso,
    MAX(peso_kg)                     AS maior_peso,
    (SELECT nome FROM animal ORDER BY peso_kg DESC LIMIT 1) AS animal_mais_pesado,
    MIN(peso_kg)                     AS menor_peso,
    (SELECT nome FROM animal ORDER BY peso_kg ASC  LIMIT 1) AS animal_mais_leve
FROM animal;

-- 3.11
SELECT c.nome AS clinica, COUNT(a.id_animal) AS total_animais
FROM clinica c
LEFT JOIN animal a ON a.id_clinica = c.id_clinica
GROUP BY c.id_clinica, c.nome;

-- 3.12
SELECT c.nome AS clinica, COUNT(a.id_animal) AS total_animais
FROM clinica c
JOIN animal a ON a.id_clinica = c.id_clinica
GROUP BY c.id_clinica, c.nome
HAVING COUNT(a.id_animal) >= 2;

-- 3.13
SELECT a.nome AS animal, c.nome AS clinica
FROM animal a
JOIN clinica c ON c.id_clinica = a.id_clinica
WHERE a.peso_kg > 20;

-- 3.14
SELECT t.nome AS tutor, a.nome AS animal, co.data_consulta
FROM consulta co
JOIN tutor  t ON t.id_tutor  = co.id_tutor
JOIN animal a ON a.id_animal = co.id_animal
ORDER BY co.data_consulta;

-- 3.15
SELECT t.nome AS tutor,
       SUM(co.qtd_sessoes * co.valor_sessao) AS total_gasto
FROM tutor t
JOIN consulta co ON co.id_tutor = t.id_tutor
GROUP BY t.id_tutor, t.nome
ORDER BY total_gasto DESC;

-- 3.16
SELECT t.*
FROM tutor t
LEFT JOIN consulta co ON co.id_tutor = t.id_tutor
WHERE co.id_consulta IS NULL;

-- 3.17
SELECT DATE_FORMAT(data_consulta, '%Y-%m') AS mes,
       SUM(qtd_sessoes * valor_sessao)     AS faturamento
FROM consulta
GROUP BY DATE_FORMAT(data_consulta, '%Y-%m')
ORDER BY mes;

-- 3.18  (trata empates: retorna todos os animais com o maior total de sessões)
SELECT a.nome AS animal,
       SUM(c.qtd_sessoes) AS total_sessoes,
       v.nome AS veterinario
FROM consulta c
JOIN animal a      ON a.id_animal = c.id_animal
JOIN veterinario v ON v.id_veterinario = a.id_veterinario
GROUP BY a.id_animal, a.nome, v.nome
ORDER BY total_sessoes DESC
LIMIT 1;