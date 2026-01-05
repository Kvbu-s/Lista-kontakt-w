#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <locale>

using namespace std;

// ==================== KLASA WALIDATOR ====================
class Walidator {
public:
    static bool walidujTelefon(const string& telefon) {
        if (telefon.length() != 9) return false;
        for (char c : telefon) {
            if (!isdigit(c)) return false;
        }
        return true;
    }

    static bool walidujEmail(const string& email) {
        size_t at = email.find('@');
        size_t dot = email.find('.', at);
        return (at != string::npos && dot != string::npos && at > 0 && dot > at + 1);
    }

    static bool walidujTekst(const string& tekst) {
        if (tekst.empty()) return false;
        for (char c : tekst) {
            if (!isalpha(c) && !isspace(c)) return false;
        }
        return true;
    }

    static bool walidujPuste(const string& tekst) {
        return !tekst.empty() && tekst.find_first_not_of(' ') != string::npos;
    }

    static string czysciBialeZnaki(string tekst) {
        // Usuń spacje z początku
        size_t start = tekst.find_first_not_of(" \t\n\r");
        if (start == string::npos) return "";

        // Usuń spacje z końca
        size_t end = tekst.find_last_not_of(" \t\n\r");
        return tekst.substr(start, end - start + 1);
    }

    static bool sprawdzDlugosc(const string& tekst, int min, int max) {
        int len = tekst.length();
        return len >= min && len <= max;
    }
};

// ==================== KLASA KONTAKT ====================
class Kontakt {
private:
    string imie;
    string nazwisko;
    string numerTelefonu;
    string email;
    string adres;

public:
    // Konstruktor domyślny
    Kontakt() : imie(""), nazwisko(""), numerTelefonu(""), email(""), adres("") {}

    // Konstruktor z parametrami
    Kontakt(string i, string n, string tel, string e, string adr)
        : imie(i), nazwisko(n), numerTelefonu(tel), email(e), adres(adr) {}

    // Gettery
    string getImie() const { return imie; }
    string getNazwisko() const { return nazwisko; }
    string getNumerTelefonu() const { return numerTelefonu; }
    string getEmail() const { return email; }
    string getAdres() const { return adres; }

    // Settery
    void setImie(const string& i) { imie = i; }
    void setNazwisko(const string& n) { nazwisko = n; }
    void setNumerTelefonu(const string& tel) { numerTelefonu = tel; }
    void setEmail(const string& e) { email = e; }
    void setAdres(const string& adr) { adres = adr; }

    void wyswietl() const {
        cout << "   Imię: " << imie << endl;
        cout << "   Nazwisko: " << nazwisko << endl;
        cout << "   Telefon: " << numerTelefonu << endl;
        cout << "   E-mail: " << email << endl;
        cout << "   Adres: " << adres << endl;
    }

    void wyswietlKrotko(int index) const {
        cout << "[" << setw(1) << index << "] "
             << setw(15) << left << imie
             << setw(15) << left << nazwisko
             << setw(13) << left << numerTelefonu
             << setw(25) << left << email << endl;
    }

    void edytuj() {
        string temp;
        cout << "\nObecne dane:\n";
        wyswietl();

        cout << "\n1. Imię\n2. Nazwisko\n3. Telefon\n4. E-mail\n5. Adres\n";
        cout << "\nKtóre pole chcesz edytować (1-5)? ";
        int wybor;
        cin >> wybor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(wybor) {
            case 1:
                do {
                    cout << "Nowe imię: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujTekst(temp)) {
                        cout << "Błąd: Imię może zawierać tylko litery!\n";
                    }
                } while (!Walidator::walidujTekst(temp));
                setImie(temp);
                break;
            case 2:
                do {
                    cout << "Nowe nazwisko: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujTekst(temp)) {
                        cout << "Błąd: Nazwisko może zawierać tylko litery!\n";
                    }
                } while (!Walidator::walidujTekst(temp));
                setNazwisko(temp);
                break;
            case 3:
                do {
                    cout << "Nowy numer telefonu: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujTelefon(temp)) {
                        cout << "Błąd: Numer telefonu musi zawierać dokładnie 9 cyfr!\n";
                    }
                } while (!Walidator::walidujTelefon(temp));
                setNumerTelefonu(temp);
                break;
            case 4:
                do {
                    cout << "Nowy e-mail: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujEmail(temp)) {
                        cout << "Błąd: Nieprawidłowy format e-mail!\n";
                    }
                } while (!Walidator::walidujEmail(temp));
                setEmail(temp);
                break;
            case 5:
                cout << "Nowy adres: ";
                getline(cin, temp);
                temp = Walidator::czysciBialeZnaki(temp);
                setAdres(temp);
                break;
            default:
                cout << "Nieprawidłowy wybór!\n";
                return;
        }
        cout << "\n Kontakt został zaktualizowany!\n";
    }

    // Funkcja do sprawdzenia czy kontakty są takie same
    bool operator==(const Kontakt& other) const {
        return imie == other.imie &&
               nazwisko == other.nazwisko &&
               numerTelefonu == other.numerTelefonu &&
               email == other.email &&
               adres == other.adres;
    }

    // Funkcja do sprawdzenia czy ma taki sam numer telefonu
    bool maTenSamTelefon(const string& telefon) const {
        return numerTelefonu == telefon;
    }

    // Funkcja do sprawdzenia czy ma taki sam email
    bool maTenSamEmail(const string& mail) const {
        return email == mail;
    }
};

// ==================== KLASA ZARZADCA PLIKOW ====================
class ZarzadcaPlikow {
private:
    string nazwaPliku;

public:
    ZarzadcaPlikow(const string& nazwa = "kontakty.txt") : nazwaPliku(nazwa) {}

    bool zapiszKontakty(const vector<Kontakt>& kontakty) {
        ofstream plik(nazwaPliku);
        if (!plik.is_open()) {
            cout << "Błąd: Nie można otworzyć pliku do zapisu!\n";
            return false;
        }

        for (const auto& k : kontakty) {
            plik << k.getImie() << "|"
                 << k.getNazwisko() << "|"
                 << k.getNumerTelefonu() << "|"
                 << k.getEmail() << "|"
                 << k.getAdres() << "\n";
        }

        plik.close();
        return true;
    }

    bool wczytajKontakty(vector<Kontakt>& kontakty) {
        ifstream plik(nazwaPliku);
        if (!plik.is_open()) {
            return false; // Plik nie istnieje - nie błąd, po prostu brak danych
        }

        kontakty.clear();
        string linia;

        while (getline(plik, linia)) {
            size_t pos = 0;
            vector<string> dane;

            // Parsowanie linii
            while ((pos = linia.find('|')) != string::npos) {
                dane.push_back(linia.substr(0, pos));
                linia.erase(0, pos + 1);
            }
            dane.push_back(linia); // Ostatni element

            if (dane.size() == 5) {
                Kontakt k(dane[0], dane[1], dane[2], dane[3], dane[4]);
                kontakty.push_back(k);
            }
        }

        plik.close();
        return true;
    }

    bool sprawdzPlik() {
        ifstream plik(nazwaPliku);
        return plik.good();
    }
};

// ==================== KLASA LISTA KONTAKTOW ====================
class ListaKontaktow {
private:
    vector<Kontakt> kontakty;
    ZarzadcaPlikow zarzadca;

    // Funkcje pomocnicze do sprawdzania duplikatów
    bool czyIstniejeTelefon(const string& telefon, int ignorujIndex = -1) const {
        for (size_t i = 0; i < kontakty.size(); i++) {
            if (ignorujIndex != -1 && static_cast<size_t>(ignorujIndex) == i) {
                continue; // Pomijamy kontakt, który edytujemy
            }
            if (kontakty[i].maTenSamTelefon(telefon)) {
                return true;
            }
        }
        return false;
    }

    bool czyIstniejeEmail(const string& email, int ignorujIndex = -1) const {
        for (size_t i = 0; i < kontakty.size(); i++) {
            if (ignorujIndex != -1 && static_cast<size_t>(ignorujIndex) == i) {
                continue; // Pomijamy kontakt, który edytujemy
            }
            if (kontakty[i].maTenSamEmail(email)) {
                return true;
            }
        }
        return false;
    }

    bool czyIstniejeKontakt(const Kontakt& kontakt, int ignorujIndex = -1) const {
        for (size_t i = 0; i < kontakty.size(); i++) {
            if (ignorujIndex != -1 && static_cast<size_t>(ignorujIndex) == i) {
                continue; // Pomijamy kontakt, który edytujemy
            }
            if (kontakty[i] == kontakt) {
                return true;
            }
        }
        return false;
    }

    void wyswietlListeNumerowana() const {
        if (kontakty.empty()) {
            cout << "Lista kontaktów jest pusta!\n";
            return;
        }

        cout << "\n" << string(85, '=') << "\n";
        cout << "                          LISTA KONTAKTÓW (NUMEROWANA)\n";
        cout << string(85, '=') << "\n\n";

        cout << left;
        cout << setw(5) << "Nr" << setw(15) << "Imię" << setw(15) << "Nazwisko"
             << setw(13) << "Telefon" << setw(25) << "E-mail" << endl;
        cout << string(78, '-') << endl;

        for (size_t i = 0; i < kontakty.size(); i++) {
            cout << "[" << setw(1) << i + 1 << "] "
                 << setw(15) << kontakty[i].getImie()
                 << setw(15) << kontakty[i].getNazwisko()
                 << setw(13) << kontakty[i].getNumerTelefonu()
                 << setw(25) << kontakty[i].getEmail() << endl;
        }
        cout << string(78, '-') << endl;
        cout << "Łącznie: " << kontakty.size() << " kontaktów\n";
    }

public:
    ListaKontaktow() : zarzadca("kontakty.txt") {
        // Wczytaj kontakty przy starcie
        zarzadca.wczytajKontakty(kontakty);
    }

    bool walidujDane(const string& imie, const string& nazwisko, const string& telefon, const string& email) {
        if (!Walidator::walidujTekst(imie)) {
            cout << "Błąd: Imię może zawierać tylko litery!\n";
            return false;
        }
        if (!Walidator::walidujTekst(nazwisko)) {
            cout << "Błąd: Nazwisko może zawierać tylko litery!\n";
            return false;
        }
        if (!Walidator::walidujTelefon(telefon)) {
            cout << "Błąd: Numer telefonu musi zawierać dokładnie 9 cyfr!\n";
            return false;
        }
        if (!Walidator::walidujEmail(email)) {
            cout << "Błąd: Nieprawidłowy format e-mail!\n";
            return false;
        }
        return true;
    }

    void dodajKontakt() {
        string imie, nazwisko, telefon, email, adres;

        cout << "\n ---------------------------------------------------------\n";
        cout << "|               DODAWANIE NOWEGO KONTAKTU                 |\n";
        cout << " ---------------------------------------------------------\n\n";

        do {
            cout << "Imię: ";
            getline(cin, imie);
            imie = Walidator::czysciBialeZnaki(imie);
            if (!Walidator::walidujTekst(imie)) {
                cout << "Błąd: Imię może zawierać tylko litery!\n";
            }
        } while (!Walidator::walidujTekst(imie));

        do {
            cout << "Nazwisko: ";
            getline(cin, nazwisko);
            nazwisko = Walidator::czysciBialeZnaki(nazwisko);
            if (!Walidator::walidujTekst(nazwisko)) {
                cout << "Błąd: Nazwisko może zawierać tylko litery!\n";
            }
        } while (!Walidator::walidujTekst(nazwisko));

        do {
            cout << "Numer telefonu (9 cyfr): ";
            getline(cin, telefon);
            telefon = Walidator::czysciBialeZnaki(telefon);
            if (!Walidator::walidujTelefon(telefon)) {
                cout << "Błąd: Numer telefonu musi zawierać dokładnie 9 cyfr!\n";
            } else if (czyIstniejeTelefon(telefon)) {
                cout << "Błąd: Ten numer telefonu jest już przypisany do innego kontaktu!\n";
                telefon = ""; // Resetuj, aby ponowić pętlę
            }
        } while (!Walidator::walidujTelefon(telefon) || telefon.empty());

        do {
            cout << "Adres e-mail: ";
            getline(cin, email);
            email = Walidator::czysciBialeZnaki(email);
            if (!Walidator::walidujEmail(email)) {
                cout << "Błąd: Nieprawidłowy format e-mail!\n";
            } else if (czyIstniejeEmail(email)) {
                cout << "Błąd: Ten adres e-mail jest już przypisany do innego kontaktu!\n";
                email = ""; // Resetuj, aby ponowić pętlę
            }
        } while (!Walidator::walidujEmail(email) || email.empty());

        cout << "Adres zamieszkania: ";
        getline(cin, adres);
        adres = Walidator::czysciBialeZnaki(adres);

        Kontakt nowyKontakt(imie, nazwisko, telefon, email, adres);

        // Sprawdź czy taki sam kontakt już istnieje
        if (czyIstniejeKontakt(nowyKontakt)) {
            cout << "\nBłąd: Taki kontakt już istnieje w książce adresowej!\n";
            return;
        }

        kontakty.push_back(nowyKontakt);

        cout << "\n Kontakt został pomyślnie dodany!\n";
    }

    void wyswietlKontakty() {
        if (kontakty.empty()) {
            cout << "\nLista kontaktów jest pusta!\n";
            return;
        }

        cout << "\n -----------------------------------------------------------------------------\n";
        cout << "|                        LISTA WSZYSTKICH KONTAKTÓW                           |\n";
        cout << " -----------------------------------------------------------------------------\n\n";

        cout << left;
        cout << setw(5) << "Nr" << setw(15) << "Imię" << setw(15) << "Nazwisko"
             << setw(13) << "Telefon" << setw(30) << "E-mail" << endl;
        cout << string(78, '-') << endl;

        for (size_t i = 0; i < kontakty.size(); i++) {
            cout << setw(5) << (i + 1)
                 << setw(15) << kontakty[i].getImie()
                 << setw(15) << kontakty[i].getNazwisko()
                 << setw(13) << kontakty[i].getNumerTelefonu()
                 << setw(30) << kontakty[i].getEmail() << endl;
        }

        cout << "\nLiczba kontaktów: " << kontakty.size() << endl;
    }

    void wyszukajKontakt() {
        if (kontakty.empty()) {
            cout << "\nLista kontaktów jest pusta!\n";
            return;
        }

        cout << "\n ---------------------------------------------------------\n";
        cout << "|                  WYSZUKIWANIE KONTAKTU                  |\n";
        cout << " ---------------------------------------------------------\n\n";

        cout << "Wyszukaj po:\n";
        cout << "   [1] Imię\n";
        cout << "   [2] Nazwisko\n";
        cout << "   [3] Numer telefonu\n";
        cout << "\nWybierz opcję (1-3): ";

        int wybor;
        cin >> wybor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string szukane;
        bool znaleziono = false;

        switch(wybor) {
            case 1:
                cout << "Wprowadź imię: ";
                getline(cin, szukane);
                szukane = Walidator::czysciBialeZnaki(szukane);

                cout << "\nZnalezione kontakty:\n";
                cout << string(78, '-') << endl;
                for (size_t i = 0; i < kontakty.size(); i++) {
                    if (kontakty[i].getImie() == szukane) {
                        cout << "[" << i + 1 << "] ";
                        kontakty[i].wyswietlKrotko(i + 1);
                        znaleziono = true;
                    }
                }
                cout << string(78, '-') << endl;
                break;

            case 2:
                cout << "Wprowadź nazwisko: ";
                getline(cin, szukane);
                szukane = Walidator::czysciBialeZnaki(szukane);

                cout << "\nZnalezione kontakty:\n";
                cout << string(78, '-') << endl;
                for (size_t i = 0; i < kontakty.size(); i++) {
                    if (kontakty[i].getNazwisko() == szukane) {
                        cout << "[" << i + 1 << "] ";
                        kontakty[i].wyswietlKrotko(i + 1);
                        znaleziono = true;
                    }
                }
                cout << string(78, '-') << endl;
                break;

            case 3:
                cout << "Wprowadź numer telefonu: ";
                getline(cin, szukane);
                szukane = Walidator::czysciBialeZnaki(szukane);

                for (size_t i = 0; i < kontakty.size(); i++) {
                    if (kontakty[i].getNumerTelefonu() == szukane) {
                        cout << "\nZnaleziono kontakt:\n\n";
                        cout << "[" << i + 1 << "] ";
                        kontakty[i].wyswietl();
                        znaleziono = true;
                        break;
                    }
                }
                break;

            default:
                cout << "Nieprawidłowy wybór!\n";
                return;
        }

        if (!znaleziono) {
            cout << "\nNie znaleziono kontaktu o podanych kryteriach.\n";
        }
    }

    void edytujKontakt() {
        if (kontakty.empty()) {
            cout << "\nLista kontaktów jest pusta!\n";
            return;
        }

        cout << "\n ---------------------------------------------------------\n";
        cout << "|                    EDYCJA KONTAKTU                      |\n";
        cout << " ---------------------------------------------------------\n\n";

        // Wyświetl numerowaną listę kontaktów
        wyswietlListeNumerowana();

        cout << "\nPodaj numer indeksu kontaktu do edycji: ";
        int index;
        cin >> index;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (index < 1 || index > static_cast<int>(kontakty.size())) {
            cout << "\nBłąd: Nieprawidłowy numer indeksu!\n";
            return;
        }

        int actualIndex = index - 1;
        cout << "\nWybrany kontakt do edycji:\n";
        cout << "[" << index << "] ";
        kontakty[actualIndex].wyswietl();

        string temp;
        cout << "\n1. Imię\n2. Nazwisko\n3. Telefon\n4. E-mail\n5. Adres\n";
        cout << "\nKtóre pole chcesz edytować (1-5)? ";
        int wybor;
        cin >> wybor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(wybor) {
            case 1:
                do {
                    cout << "Nowe imię: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujTekst(temp)) {
                        cout << "Błąd: Imię może zawierać tylko litery!\n";
                    }
                } while (!Walidator::walidujTekst(temp));
                kontakty[actualIndex].setImie(temp);
                break;
            case 2:
                do {
                    cout << "Nowe nazwisko: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujTekst(temp)) {
                        cout << "Błąd: Nazwisko może zawierać tylko litery!\n";
                    }
                } while (!Walidator::walidujTekst(temp));
                kontakty[actualIndex].setNazwisko(temp);
                break;
            case 3:
                do {
                    cout << "Nowy numer telefonu: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujTelefon(temp)) {
                        cout << "Błąd: Numer telefonu musi zawierać dokładnie 9 cyfr!\n";
                    } else if (czyIstniejeTelefon(temp, actualIndex)) {
                        cout << "Błąd: Ten numer telefonu jest już przypisany do innego kontaktu!\n";
                        temp = "";
                    }
                } while (!Walidator::walidujTelefon(temp) || temp.empty());
                kontakty[actualIndex].setNumerTelefonu(temp);
                break;
            case 4:
                do {
                    cout << "Nowy e-mail: ";
                    getline(cin, temp);
                    temp = Walidator::czysciBialeZnaki(temp);
                    if (!Walidator::walidujEmail(temp)) {
                        cout << "Błąd: Nieprawidłowy format e-mail!\n";
                    } else if (czyIstniejeEmail(temp, actualIndex)) {
                        cout << "Błąd: Ten adres e-mail jest już przypisany do innego kontaktu!\n";
                        temp = "";
                    }
                } while (!Walidator::walidujEmail(temp) || temp.empty());
                kontakty[actualIndex].setEmail(temp);
                break;
            case 5:
                cout << "Nowy adres: ";
                getline(cin, temp);
                temp = Walidator::czysciBialeZnaki(temp);
                kontakty[actualIndex].setAdres(temp);
                break;
            default:
                cout << "Nieprawidłowy wybór!\n";
                return;
        }
        cout << "\n Kontakt został zaktualizowany!\n";
    }

    void usunKontakt() {
        if (kontakty.empty()) {
            cout << "\nLista kontaktów jest pusta!\n";
            return;
        }

        cout << "\n ---------------------------------------------------------\n";
        cout << "|                   USUWANIE KONTAKTU                     |\n";
        cout << " ---------------------------------------------------------\n\n";

        // Wyświetl numerowaną listę kontaktów
        wyswietlListeNumerowana();

        cout << "\nPodaj numer indeksu kontaktu do usunięcia: ";
        int index;
        cin >> index;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (index < 1 || index > static_cast<int>(kontakty.size())) {
            cout << "\nBłąd: Nieprawidłowy numer indeksu!\n";
            return;
        }

        int actualIndex = index - 1;
        cout << "\nWybrany kontakt do usunięcia:\n";
        cout << "[" << index << "] ";
        kontakty[actualIndex].wyswietl();

        cout << "\nUWAGA: Ta operacja jest nieodwracalna!\n";
        cout << "Czy na pewno chcesz usunąć ten kontakt? (T/N): ";

        char potwierdzenie;
        cin >> potwierdzenie;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (potwierdzenie == 'T' || potwierdzenie == 't') {
            kontakty.erase(kontakty.begin() + actualIndex);
            cout << "\n Kontakt został usunięty!\n";
        } else {
            cout << "\nOperacja anulowana.\n";
        }
    }

    void sortujKontakty() {
        if (kontakty.empty()) {
            cout << "\nLista kontaktów jest pusta!\n";
            return;
        }

        cout << "\n ---------------------------------------------------------\n";
        cout << "|                  SORTOWANIE KONTAKTÓW                   |\n";
        cout << " ---------------------------------------------------------\n\n";

        cout << "Sortuj według:\n";
        cout << "   [1] Nazwisko (A-Z)\n";
        cout << "   [2] Nazwisko (Z-A)\n";
        cout << "   [3] Imię (A-Z)\n";
        cout << "   [4] Numer telefonu\n";
        cout << "\nWybierz opcję (1-4): ";

        int wybor;
        cin >> wybor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(wybor) {
            case 1:
                sort(kontakty.begin(), kontakty.end(),
                     [](const Kontakt& a, const Kontakt& b) {
                         return a.getNazwisko() < b.getNazwisko();
                     });
                cout << "\n Kontakty zostały posortowane według nazwiska (A-Z)\n";
                break;

            case 2:
                sort(kontakty.begin(), kontakty.end(),
                     [](const Kontakt& a, const Kontakt& b) {
                         return a.getNazwisko() > b.getNazwisko();
                     });
                cout << "\n Kontakty zostały posortowane według nazwiska (Z-A)\n";
                break;

            case 3:
                sort(kontakty.begin(), kontakty.end(),
                     [](const Kontakt& a, const Kontakt& b) {
                         return a.getImie() < b.getImie();
                     });
                cout << "\n Kontakty zostały posortowane według imienia (A-Z)\n";
                break;

            case 4:
                sort(kontakty.begin(), kontakty.end(),
                     [](const Kontakt& a, const Kontakt& b) {
                         return a.getNumerTelefonu() < b.getNumerTelefonu();
                     });
                cout << "\n Kontakty zostały posortowane według numeru telefonu\n";
                break;

            default:
                cout << "Nieprawidłowy wybór!\n";
                return;
        }
    }

    void zapiszDoPliku() {
        cout << "\n ---------------------------------------------------------\n";
        cout << "|               ZAPIS KONTAKTÓW DO PLIKU                  |\n";
        cout << " ---------------------------------------------------------\n\n";

        if (zarzadca.zapiszKontakty(kontakty)) {
            cout << " Pomyślnie zapisano " << kontakty.size() << " kontaktów do pliku:\n";
            cout << "  kontakty.txt\n";
        } else {
            cout << " Błąd podczas zapisu do pliku!\n";
        }
    }

    void wczytajZPliku() {
        cout << "\n ---------------------------------------------------------\n";
        cout << "|              WCZYTYWANIE KONTAKTÓW Z PLIKU              |\n";
        cout << " ---------------------------------------------------------\n\n";

        if (zarzadca.wczytajKontakty(kontakty)) {
            cout << " Pomyślnie wczytano " << kontakty.size() << " kontaktów z pliku:\n";
            cout << "  kontakty.txt\n";
        } else {
            cout << " Nie można otworzyć pliku lub plik nie istnieje.\n";
        }
    }

    int getLiczbaKontaktow() const {
        return kontakty.size();
    }
};

// ==================== KLASA MENU ====================
class Menu {
private:
    ListaKontaktow lista;

    void czyscEkran() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void wyswietlNaglowek() {
        cout << "\n ---------------------------------------------------------\n";
        cout << "|              LISTA KONTAKTÓW - ZARZĄDZANIE              |\n";
        cout << " ---------------------------------------------------------\n\n";
    }

    void czekajNaEnter() {
        cout << "\nNaciśnij Enter aby kontynuować...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void wyswietlBlad(const string& komunikat) {
        cout << "\nBŁĄD: " << komunikat << "\n";
    }

public:
    void wyswietlMenu() {
        cout << "   [1] Dodaj nowy kontakt\n";
        cout << "   [2] Edytuj istniejący kontakt\n";
        cout << "   [3] Usuń kontakt\n";
        cout << "   [4] Wyświetl wszystkie kontakty\n";
        cout << "   [5] Wyszukaj kontakt\n";
        cout << "   [6] Sortuj kontakty\n";
        cout << "   [7] Zapisz kontakty do pliku\n";
        cout << "   [8] Wczytaj kontakty z pliku\n";
        cout << "   [9] Wyjście z aplikacji\n";
        cout << "\n" << string(59, '-') << "\n\n";
    }

    int pobierzWybor() {
        int wybor;
        cout << "Wybierz opcję (1-9): ";
        cin >> wybor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return wybor;
    }

    void uruchom() {
        int wybor;

        do {
            czyscEkran();
            wyswietlNaglowek();
            wyswietlMenu();
            wybor = pobierzWybor();

            czyscEkran();

            switch(wybor) {
                case 1:
                    lista.dodajKontakt();
                    czekajNaEnter();
                    break;

                case 2:
                    lista.edytujKontakt();
                    czekajNaEnter();
                    break;

                case 3:
                    lista.usunKontakt();
                    czekajNaEnter();
                    break;

                case 4:
                    lista.wyswietlKontakty();
                    czekajNaEnter();
                    break;

                case 5:
                    lista.wyszukajKontakt();
                    czekajNaEnter();
                    break;

                case 6:
                    lista.sortujKontakty();
                    czekajNaEnter();
                    break;

                case 7:
                    lista.zapiszDoPliku();
                    czekajNaEnter();
                    break;

                case 8:
                    lista.wczytajZPliku();
                    czekajNaEnter();
                    break;

                case 9:
                    // Automatyczny zapis przed wyjściem
                    lista.zapiszDoPliku();
                    cout << "\n Dziękujemy za skorzystanie z aplikacji!\n";
                    cout << "  Do widzenia!\n\n";
                    break;

                default:
                    wyswietlBlad("Nieprawidłowy wybór! Wybierz opcję 1-9.");
                    czekajNaEnter();
                    break;
            }

        } while (wybor != 9);
    }
};

// ==================== FUNKCJA GŁÓWNA ====================
int main() {
    #ifdef _WIN32
        system("chcp 65001 > nul");
        setlocale(LC_ALL, "pl_PL.UTF-8");
    #endif

    Menu menu;
    menu.uruchom();
    return 0;
}
