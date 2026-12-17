-- Krok 1: przygotowanie bazy sakila (MySQL Workbench, połączenie jako root).
-- ZMIEN_TO_HASLO zamień na własne hasło; to samo hasło ustaw w zmiennej LAB_MYSQL_HASLO.

SELECT COUNT(*) FROM sakila.actor;   -- oczekiwany wynik: 200
DESCRIBE sakila.actor;

CREATE USER IF NOT EXISTS 'lab_user'@'localhost' IDENTIFIED BY 'ZMIEN_TO_HASLO';
GRANT SELECT, INSERT, UPDATE, DELETE ON sakila.* TO 'lab_user'@'localhost';
SHOW GRANTS FOR 'lab_user'@'localhost';
