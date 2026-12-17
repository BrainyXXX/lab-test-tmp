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

	// Parametry i wynik pobrania jednej strony listy aktorów (stronicowanie)
	public ref class ParametryListy {
	public:
		String^ Fraza;
		int NaStrone;          // 0 = wszystkie rekordy
		int NumerStrony;       // od 0
		int IdDoZaznaczenia;   // > 0: pokaż stronę, na której jest ten aktor
	};

	public ref class StronaListy {
	public:
		DataTable^ Tabela;
		int Wszystkich;
		int NumerStrony;
		int LiczbaStron;
		bool Stronicowanie;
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

		// R: jedna strona listy (LIMIT / OFFSET)
		static DataTable^ Pobierz(String^ fraza, int ile, int od) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"SELECT actor_id AS Id, first_name AS Imie, last_name AS Nazwisko, "
				L"last_update AS Zmieniono FROM actor "
				L"WHERE first_name LIKE @fraza OR last_name LIKE @fraza "
				L"ORDER BY last_name, first_name, actor_id "
				L"LIMIT @ile OFFSET @od",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@fraza", L"%" + fraza + L"%");
			polecenie.Parameters->AddWithValue(L"@ile", ile);
			polecenie.Parameters->AddWithValue(L"@od", od);

			MySqlDataAdapter adapter(%polecenie);
			DataTable^ tabela = gcnew DataTable();
			adapter.Fill(tabela);
			return tabela;
		}

		// liczba aktorów pasujących do filtra
		static int Policz(String^ fraza) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"SELECT COUNT(*) FROM actor WHERE first_name LIKE @fraza OR last_name LIKE @fraza",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@fraza", L"%" + fraza + L"%");
			polaczenie.Open();
			return Convert::ToInt32(polecenie.ExecuteScalar());
		}

		// pozycja aktora (od 0) na posortowanej liście z filtrem; -1 gdy aktor nie pasuje do filtra
		static int Pozycja(String^ fraza, int id) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"SELECT (SELECT COUNT(*) FROM actor a "
				L"WHERE (a.first_name LIKE @fraza OR a.last_name LIKE @fraza) "
				L"AND (a.last_name, a.first_name, a.actor_id) < (w.last_name, w.first_name, w.actor_id)) "
				L"FROM actor w "
				L"WHERE w.actor_id = @id AND (w.first_name LIKE @fraza OR w.last_name LIKE @fraza)",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@fraza", L"%" + fraza + L"%");
			polecenie.Parameters->AddWithValue(L"@id", id);
			polaczenie.Open();
			Object^ wynik = polecenie.ExecuteScalar();
			if (wynik == nullptr || dynamic_cast<DBNull^>(wynik) != nullptr) { return -1; }
			return Convert::ToInt32(wynik);
		}

		// strona listy do wyświetlenia: liczy rekordy i strony, w razie potrzeby przechodzi na stronę z aktorem
		static StronaListy^ PobierzStrone(ParametryListy^ parametry) {
			StronaListy^ wynik = gcnew StronaListy();
			wynik->Stronicowanie = parametry->NaStrone > 0;
			if (!wynik->Stronicowanie) {
				wynik->Tabela = Pobierz(parametry->Fraza);
				wynik->Wszystkich = wynik->Tabela->Rows->Count;
				wynik->NumerStrony = 0;
				wynik->LiczbaStron = 1;
				return wynik;
			}
			wynik->Wszystkich = Policz(parametry->Fraza);
			wynik->LiczbaStron = Math::Max(1, (wynik->Wszystkich + parametry->NaStrone - 1) / parametry->NaStrone);
			int strona = parametry->NumerStrony;
			if (parametry->IdDoZaznaczenia > 0) {
				int pozycja = Pozycja(parametry->Fraza, parametry->IdDoZaznaczenia);
				if (pozycja >= 0) { strona = pozycja / parametry->NaStrone; }
			}
			wynik->NumerStrony = Math::Min(Math::Max(strona, 0), wynik->LiczbaStron - 1);
			wynik->Tabela = Pobierz(parametry->Fraza, parametry->NaStrone,
				wynik->NumerStrony * parametry->NaStrone);
			return wynik;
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

		// U: zapis zmian wprowadzonych bezpośrednio w siatce.
		// MySqlCommandBuilder buduje polecenie UPDATE na podstawie zapytania SELECT z kluczem głównym.
		static int ZapiszSiatke(DataTable^ tabela) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlDataAdapter adapter(
				L"SELECT actor_id AS Id, first_name AS Imie, last_name AS Nazwisko FROM actor",
				%polaczenie);
			MySqlCommandBuilder budowniczy(%adapter);
			budowniczy.ConflictOption = ConflictOption::OverwriteChanges;   // WHERE tylko po kluczu
			return adapter.Update(tabela);
		}
	};

	public ref class FilmRepozytorium abstract sealed {
	public:
		// R: filmy, w których zagrał aktor (złączenie film_actor i film), tylko odczyt
		static DataTable^ PobierzDlaAktora(int idAktora) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"SELECT f.film_id AS Id, f.title AS Tytul, f.release_year AS Rok, c.name AS Kategoria "
				L"FROM film_actor fa "
				L"JOIN film f ON f.film_id = fa.film_id "
				L"LEFT JOIN film_category fc ON fc.film_id = f.film_id "
				L"LEFT JOIN category c ON c.category_id = fc.category_id "
				L"WHERE fa.actor_id = @id "
				L"ORDER BY f.title",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@id", idAktora);

			MySqlDataAdapter adapter(%polecenie);
			DataTable^ tabela = gcnew DataTable();
			adapter.Fill(tabela);
			return tabela;
		}
	};

	// Zadanie dodatkowe 7: CRUD dla tabeli category (ten sam wzorzec repozytorium)
	public ref class KategoriaRepozytorium abstract sealed {
	public:
		// R: pobranie kategorii z filtrem po nazwie
		static DataTable^ Pobierz(String^ fraza) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"SELECT category_id AS Id, name AS Nazwa, last_update AS Zmieniono FROM category "
				L"WHERE name LIKE @fraza ORDER BY name",
				%polaczenie);
			polecenie.Parameters->AddWithValue(L"@fraza", L"%" + fraza + L"%");

			MySqlDataAdapter adapter(%polecenie);
			DataTable^ tabela = gcnew DataTable();
			adapter.Fill(tabela);
			return tabela;
		}

		// C: dodanie kategorii, zwraca nowy category_id
		static int Dodaj(String^ nazwa) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(L"INSERT INTO category (name) VALUES (@nazwa)", %polaczenie);
			polecenie.Parameters->AddWithValue(L"@nazwa", nazwa);
			polaczenie.Open();
			polecenie.ExecuteNonQuery();
			return (int)polecenie.LastInsertedId;
		}

		// U: zmiana nazwy kategorii
		static int Zmien(int id, String^ nazwa) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(
				L"UPDATE category SET name = @nazwa WHERE category_id = @id", %polaczenie);
			polecenie.Parameters->AddWithValue(L"@nazwa", nazwa);
			polecenie.Parameters->AddWithValue(L"@id", id);
			polaczenie.Open();
			return polecenie.ExecuteNonQuery();
		}

		// D: usunięcie kategorii
		static int Usun(int id) {
			MySqlConnection polaczenie(Konfiguracja::ConnectionString());
			MySqlCommand polecenie(L"DELETE FROM category WHERE category_id = @id", %polaczenie);
			polecenie.Parameters->AddWithValue(L"@id", id);
			polaczenie.Open();
			return polecenie.ExecuteNonQuery();
		}
	};
}
