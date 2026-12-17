#pragma once

using namespace System;
using namespace System::Data;
using namespace MySql::Data::MySqlClient;

namespace BazaMySQL {

	public ref class Konfiguracja abstract sealed {
	public:
		static String^ ConnectionString() {
			String^ haslo = Environment::GetEnvironmentVariable(L"LAB_MYSQL_HASLO");
			if (String::IsNullOrEmpty(haslo)) {
				throw gcnew InvalidOperationException(
					L"Brak zmiennej środowiskowej LAB_MYSQL_HASLO.");
			}
			MySqlConnectionStringBuilder build;
			build.Server = L"localhost";
			build.Port = 3306;
			build.UserID = L"lab_user";
			build.Password = haslo;
			build.Database = L"sakila";
			build.CharacterSet = L"utf8mb4";
			return build.ConnectionString;
		}
	};

	public ref class AktorRepozytorium abstract sealed {
	public:
		// R: pobranie aktorów, opcjonalnie z filtrem po imieniu lub nazwisku
		static DataTable^ Pobierz(String^ fraza) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"SELECT actor_id AS Id, first_name AS Imie, last_name AS Nazwisko, "
				L"last_update AS Zmieniono FROM actor "
				L"WHERE first_name LIKE @fraza OR last_name LIKE @fraza "
				L"ORDER BY last_name, first_name",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@fraza", L"%" + fraza + L"%");

			MySqlDataAdapter adapter(%polecenie);
			DataTable^ tabela = gcnew DataTable();
			adapter.Fill(tabela);
			return tabela;
		}

		// C: dodanie aktora, zwraca nowy actor_id
		static int Dodaj(String^ imie, String^ nazwisko) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"INSERT INTO actor (first_name, last_name) VALUES (@imie, @nazwisko)",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@imie", imie);
			polecenie.Parameters->AddWithValue(L"@nazwisko", nazwisko);
			polaczenie.Open();
			polecenie.ExecuteNonQuery();
			return (int)polecenie.LastInsertedId;
		}

		// U: zmiana imienia i nazwiska, zwraca liczbę zmienionych wierszy
		static int Zmien(int id, String^ imie, String^ nazwisko) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"UPDATE actor SET first_name = @imie, last_name = @nazwisko "
				L"WHERE actor_id = @id",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@imie", imie);
			polecenie.Parameters->AddWithValue(L"@nazwisko", nazwisko);
			polecenie.Parameters->AddWithValue(L"@id", id);
			polaczenie.Open();
			return polecenie.ExecuteNonQuery();
		}

		// D: usunięcie aktora
		static int Usun(int id) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(L"DELETE FROM actor WHERE actor_id = @id", %polaczenie);
			polecenie.Parameters->AddWithValue(L"@id", id);
			polaczenie.Open();
			return polecenie.ExecuteNonQuery();
		}
	};
}
