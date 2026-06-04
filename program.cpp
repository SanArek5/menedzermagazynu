#include <iostream>
#include <list>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <stdexcept>
#include <cstdlib>
#include <ctime>

using namespace std;

/* ================= PRODUCT ================= */

/**
 * @class Product
 * @brief Klasa bazowa reprezentująca ogólny produkt w magazynie.
 * * Zawiera podstawowe informacje o produkcie, takie jak ID, kategoria, nazwa,
 * waga oraz dostępna ilość.
 */
class Product {
private:
    unsigned long id;     ///< Unikalny identyfikator produktu
    string category;      ///< Kategoria produktu
    string name;          ///< Nazwa produktu
    double weight;        ///< Waga produktu w kilogramach
    int amount;           ///< Ilość sztuk w magazynie

public:
    /**
     * @brief Konstruktor klasy Product.
     * @param id Unikalny identyfikator produktu.
     * @param category Nazwa kategorii.
     * @param name Nazwa produktu.
     * @param weight Waga produktu (> 0).
     * @param amount Ilość sztuk na stanie (>= 0).
     * @throw invalid_argument Jeśli waga jest <= 0 lub ilość jest < 0.
     */
    Product(unsigned long id, string category, string name, double weight, int amount)
        : id(id), category(category), name(name), weight(weight), amount(amount) {
        if (weight <= 0) throw invalid_argument("Waga musi byc wieksza od zera");
        if (amount < 0) throw invalid_argument("Ilosc nie moze byc ujemna");
    }

    /**
     * @brief Wirtualny destruktor.
     */
    virtual ~Product() {}

    /** @brief Pobiera ID produktu. */
    unsigned long getId() const { return id; }
    
    /** @brief Pobiera kategorię produktu. */
    string getCategory() const { return category; }
    
    /** @brief Pobiera nazwę produktu. */
    string getName() const { return name; }
    
    /** @brief Pobiera wagę produktu. */
    double getWeight() const { return weight; }
    
    /** @brief Pobiera ilość produktu. */
    int getAmount() const { return amount; }

    /**
     * @brief Zwraca status dostępności produktu na podstawie jego ilości.
     * @return String reprezentujący status ("Brak", "Malo", "Dostepny").
     */
    string getStatus() const {
        if (amount == 0) return "Brak";
        if (amount <= 3) return "Malo";
        return "Dostepny";
    }

    /**
     * @brief Wyświetla podstawowe informacje o produkcie na standardowe wyjście.
     */
    virtual void display() const {
        cout << "[" << category << "] " << id << " | " << name
             << " | Waga: " << weight << " | Ilosc: " << amount
             << " | Status: " << getStatus();
    }

    /**
     * @brief Zwraca dodatkowe informacje o produkcie specyficzne dla danej klasy pochodnej.
     * @return Pusty string dla klasy bazowej.
     */
    virtual string extraInfo() const { return ""; }
};

/* ================= DERIVED ================= */

/**
 * @class Food
 * @brief Klasa reprezentująca żywność, dziedzicząca po Product.
 */
class Food : public Product {
    int exp; ///< Przydatność do spożycia (w dniach)
public:
    /**
     * @brief Konstruktor klasy Food.
     * @param id ID produktu.
     * @param n Nazwa produktu.
     * @param w Waga produktu.
     * @param a Ilość produktu.
     * @param e Przydatność do spożycia (> 0).
     * @throw invalid_argument Jeśli przydatność do spożycia jest < 1.
     */
    Food(unsigned long id, string n, double w, int a, int e)
        : Product(id, "Food", n, w, a), exp(e) {
        if (e < 1) throw invalid_argument("Przydatnosc musi byc wieksza od zera");
    }
    
    /** @brief Pobiera datę ważności (w dniach). */
    int getExp() const { return exp; }

    /** @brief Wyświetla informacje o żywności. */
    void display() const override {
        Product::display();
        cout << " | Waznosc: " << exp << "\n";
    }

    /** @brief Zwraca termin ważności jako string na potrzeby zapisu do pliku. */
    string extraInfo() const override { return to_string(exp); }
};

/**
 * @class Electronics
 * @brief Klasa reprezentująca elektronikę, dziedzicząca po Product.
 */
class Electronics : public Product {
    int war; ///< Gwarancja (w miesiącach)
public:
    /**
     * @brief Konstruktor klasy Electronics.
     * @param wa Okres gwarancji w miesiącach (>= 0).
     * @throw invalid_argument Jeśli gwarancja jest ujemna.
     */
    Electronics(unsigned long id, string n, double w, int a, int wa)
        : Product(id, "Electronics", n, w, a), war(wa) {
        if (wa < 0) throw invalid_argument("Gwarancja nie moze byc ujemna");
    }
    
    /** @brief Pobiera długość gwarancji. */
    int getWarranty() const { return war; }

    /** @brief Wyświetla informacje o elektronice. */
    void display() const override {
        Product::display();
        cout << " | Gwarancja: " << war << "\n";
    }

    /** @brief Zwraca gwarancję jako string na potrzeby zapisu. */
    string extraInfo() const override { return to_string(war); }
};

/**
 * @class Furniture
 * @brief Klasa reprezentująca meble, dziedzicząca po Product.
 */
class Furniture : public Product {
    string m; ///< Materiał wykonania
    string d; ///< Wymiary mebla
public:
    /**
     * @brief Konstruktor klasy Furniture.
     * @param m Materiał wykonania (np. "Drewno").
     * @param d Wymiary (np. "100x50x200").
     */
    Furniture(unsigned long id, string n, double w, int a, string m, string d)
        : Product(id, "Furniture", n, w, a), m(m), d(d) {}

    /** @brief Pobiera materiał. */
    string getMaterial() const { return m; }
    /** @brief Pobiera wymiary. */
    string getDimensions() const { return d; }

    /** @brief Wyświetla informacje o meblach. */
    void display() const override {
        Product::display();
        cout << " | Material: " << m << " | Wymiary: " << d << "\n";
    }

    /** @brief Zwraca połączony materiał i wymiary oddzielone przecinkiem. */
    string extraInfo() const override { return m + "," + d; }
};

/**
 * @class Clothes
 * @brief Klasa reprezentująca odzież, dziedzicząca po Product.
 */
class Clothes : public Product {
    string m; ///< Materiał ubrania
public:
    /**
     * @brief Konstruktor klasy Clothes.
     * @param m Materiał ubrania (np. "Bawelna").
     */
    Clothes(unsigned long id, string n, double w, int a, string m)
        : Product(id, "Clothes", n, w, a), m(m) {}

    /** @brief Pobiera materiał ubrania. */
    string getMaterial() const { return m; }

    /** @brief Wyświetla informacje o ubraniu. */
    void display() const override {
        Product::display();
        cout << " | Material: " << m << "\n";
    }

    /** @brief Zwraca materiał ubrania do zapisu. */
    string extraInfo() const override { return m; }
};

/**
 * @class Other
 * @brief Klasa reprezentująca inne, niesklasyfikowane produkty.
 */
class Other : public Product {
    string desc; ///< Dodatkowy opis produktu
public:
    /**
     * @brief Konstruktor klasy Other.
     * @param d Krótki opis produktu.
     */
    Other(unsigned long id, string n, double w, int a, string d)
        : Product(id, "Other", n, w, a), desc(d) {}

    /** @brief Pobiera opis. */
    string getDesc() const { return desc; }   

    /** @brief Wyświetla informacje o innym produkcie. */
    void display() const override {
        Product::display();
        cout << " | Opis: " << desc << "\n";
    }

    /** @brief Zwraca opis na potrzeby zapisu do pliku. */
    string extraInfo() const override { return desc; }
};

/* ================= FILE ================= */

/**
 * @class FileManager
 * @brief Klasa narzędziowa odpowiadająca za obsługę operacji plikowych.
 */
class FileManager {
public:
    /**
     * @brief Zapisuje stan magazynu do pliku "warehouse.txt".
     * @param inv Mapa zawierająca przypisanie list produktów do ich kategorii.
     * @throw runtime_error Jeśli plik nie może zostać otwarty do zapisu.
     */
    static void save(const map<string, list<Product*>>& inv) {
        ofstream file("warehouse.txt");
        if (!file) throw runtime_error("Blad zapisu do pliku!");

        for (const auto& pair : inv) {
            file << "[" << pair.first << "]\n";
            for (auto p : pair.second) {
                file << p->getId() << "|"
                     << p->getName() << "|"
                     << p->getWeight() << "|"
                     << p->getAmount() << "|"
                     << p->extraInfo() << "\n";
            }
        }
        cout << "Zapisano\n";
    }

    /**
     * @brief Wczytuje stan magazynu z pliku "warehouse.txt".
     * @param inv Referencja do mapy magazynu, do której mają zostać załadowane dane.
     * @throw runtime_error Jeśli plik "warehouse.txt" nie istnieje.
     */
    static void load(map<string, list<Product*>>& inv) {
        ifstream file("warehouse.txt");
        if (!file) throw runtime_error("Brak pliku do wczytania!");

        string line, cat;

        while (getline(file, line)) {
            if (line.empty()) continue;

            if (line[0] == '[') {
                cat = line.substr(1, line.size() - 2);
                continue;
            }

            try {
                stringstream ss(line);
                string id_s, name, w_s, a_s, extra;

                getline(ss, id_s, '|');
                getline(ss, name, '|');
                getline(ss, w_s, '|');
                getline(ss, a_s, '|');
                getline(ss, extra);

                unsigned long id = stoul(id_s);
                double w = stod(w_s);
                int a = stoi(a_s);

                Product* p = nullptr;

                if (cat == "Food") p = new Food(id, name, w, a, stoi(extra));
                else if (cat == "Electronics") p = new Electronics(id, name, w, a, stoi(extra));
                else if (cat == "Furniture") {
                    size_t pos = extra.find(',');
                    if (pos != string::npos)
                        p = new Furniture(id, name, w, a, extra.substr(0, pos), extra.substr(pos + 1));
                    else
                        p = new Furniture(id, name, w, a, extra, "Brak");
                }
                else if (cat == "Clothes") p = new Clothes(id, name, w, a, extra);
                else p = new Other(id, name, w, a, extra);

                if (p) inv[cat].push_back(p);
            }
            catch (const exception&) {
                cout << "Pominieto uszkodzona linie w pliku.\n";
            }
        }
        cout << "Wczytano\n";
    }
};

/* ================= WAREHOUSE ================= */

/**
 * @class Warehouse
 * @brief Klasa zarządzająca pełnym asortymentem produktów.
 * * Odpowiada za przechowywanie, edycję, dodawanie, usuwanie i wyświetlanie produktów.
 */
class Warehouse {
    map<string, list<Product*>> inventory; ///< Struktura przechowująca produkty podzielone na kategorie.

    /**
     * @brief Zwalnia pamięć dla wszystkich produktów na stanie i czyści magazyn.
     */
    void clearInventory() {
        for (auto& pair : inventory) {
            for (auto p : pair.second) {
                delete p;
            }
        }
        inventory.clear();
    }

public:
    /**
     * @brief Destruktor klasy Warehouse, czyści pamięć po obiektach.
     */
    ~Warehouse() {
        clearInventory();
    }

    /**
     * @brief Generuje pseudolosowy, unikalny identyfikator dla nowego produktu.
     * @return Wygenerowany numer ID.
     */
    unsigned long generateId() {
        return ((unsigned long)rand() << 16) | rand();
    }
    
    /**
     * @brief Szuka produktu w całym magazynie na podstawie jego ID.
     * @param id Identyfikator szukanego produktu.
     * @return Wskaźnik na znaleziony obiekt, lub `nullptr` jeśli nie znaleziono.
     */
    Product* findById(unsigned long id) {
        for (auto& pair : inventory) {
            for (auto p : pair.second) {
                if (p->getId() == id) return p;
            }
        }
        return nullptr;
    }

    /**
     * @brief Interaktywne menu pozwalające na edycję istniejącego produktu.
     * * Użytkownik podaje ID, a następnie wprowadza nowe wartości. Wciśnięcie klawisza 
     * ENTER pozostawia starą wartość. Produkt jest usuwany z pamięci i tworzony na nowo 
     * ze zmienionymi atrybutami.
     */
    void editProduct() {
        cout << "Podaj ID produktu do edycji: ";
        string tmp; getline(cin, tmp);
        unsigned long id;
        try { id = stoul(tmp); }
        catch (const exception&) { cout << "Nieprawidlowe ID.\n"; return; }

        Product* p = findById(id);
        if (!p) { cout << "Nie znaleziono produktu o podanym ID.\n"; return; }

        cout << "Edytujesz: "; p->display();

        // --- nazwa ---
        string name;
        cout << "Nowa nazwa (enter = bez zmian): "; getline(cin, name);

        // --- waga ---
        double w = -1;
        while (true) {
            cout << "Nowa waga (enter = bez zmian): ";
            string s; getline(cin, s);
            if (s.empty()) { w = p->getWeight(); break; }
            try { w = stod(s); if (w > 0) break; cout << "Waga musi byc > 0.\n"; }
            catch (const exception&) { cout << "Oczekiwano wartosci liczbowej.\n"; }
        }

        // --- ilosc ---
        int a = -1;
        while (true) {
            cout << "Nowa ilosc (enter = bez zmian): ";
            string s; getline(cin, s);
            if (s.empty()) { a = p->getAmount(); break; }
            try { a = stoi(s); if (a >= 0) break; cout << "Ilosc nie moze byc ujemna.\n"; }
            catch (const exception&) { cout << "Oczekiwano liczby calkowitej.\n"; }
        }

        if (name.empty()) name = p->getName();

        string cat = p->getCategory();
        unsigned long pid = p->getId();

        int oldExp = 0, oldWar = 0;
        string oldMat = "Brak", oldDim = "Brak", oldDesc = "Brak";
        if (cat == "Food") oldExp = dynamic_cast<Food*>(p)->getExp();
        else if (cat == "Electronics") oldWar = dynamic_cast<Electronics*>(p)->getWarranty();
        else if (cat == "Furniture") {
            Furniture* f = dynamic_cast<Furniture*>(p);
            oldMat = f->getMaterial();
            oldDim = f->getDimensions();
        }
        else if (cat == "Clothes") oldMat = dynamic_cast<Clothes*>(p)->getMaterial();
        else if (cat == "Other") oldDesc = dynamic_cast<Other*>(p)->getDesc();


        inventory[cat].remove(p);
        delete p;

        if (cat == "Food") {
            int exp;
            while (true) {
                cout << "Nowa waznosc (enter = bez zmian): ";
                string s; getline(cin, s);
                if (s.empty()) { exp = oldExp; break; } 
                try { exp = stoi(s); if (exp >= 1) break; cout << "Waznosc musi byc >= 1.\n"; }
                catch (const exception&) { cout << "Bledny typ.\n"; }
            }
            inventory[cat].push_back(new Food(pid, name, w, a, exp));
        }
        else if (cat == "Electronics") {
            int war;
            while (true) {
                cout << "Nowa gwarancja (enter = bez zmian): ";
                string s; getline(cin, s);
                if (s.empty()) { war = oldWar; break; }
                try { war = stoi(s); if (war >= 0) break; cout << "Gwarancja >= 0.\n"; }
                catch (const exception&) { cout << "Bledny typ.\n"; }
            }
            inventory[cat].push_back(new Electronics(pid, name, w, a, war));
        }
        else if (cat == "Furniture") {
            string m, d;
            cout << "Nowy material (enter = bez zmian): "; getline(cin, m);
            cout << "Nowe wymiary (enter = bez zmian): "; getline(cin, d);
            if (m.empty()) m = oldMat;
            if (d.empty()) d = oldDim;
            inventory[cat].push_back(new Furniture(pid, name, w, a, m, d));
        }
        else if (cat == "Clothes") {
            string m;
            cout << "Nowy material (enter = bez zmian): "; getline(cin, m);
            if (m.empty()) m = oldMat;
            inventory[cat].push_back(new Clothes(pid, name, w, a, m));
        }
        else {
            string d;
            cout << "Nowy opis (enter = bez zmian): "; getline(cin, d);
            if (d.empty()) d = oldDesc;
            inventory[cat].push_back(new Other(pid, name, w, a, d));
        }

        cout << "Zaktualizowano.\n";
    }

    /**
     * @brief Dodaje konkretny obiekt produktu do asortymentu w pamięci.
     * @param p Wskaźnik na w pełni skonstruowany obiekt produktu.
     * @throw invalid_argument Jeśli podany wskaźnik to `nullptr`.
     */
    void addProductDirect(Product* p) {
        if (!p) throw invalid_argument("Pusty wskaznik");
        string cat = p->getCategory();
        inventory[cat].push_back(p);
    }

    /**
     * @brief Interaktywny tryb dodawania nowego produktu do magazynu.
     */
    void addProduct() {
        int ch;
        while (true) {
            cout << "1-Food 2-Electronics 3-Furniture 4-Clothes 5-Other: ";
            string tmp; getline(cin, tmp);
            try { 
                ch = stoi(tmp); 
                if (ch >= 1 && ch <= 5) break; 
                cout << "Bledny zakres.\n"; 
            }
            catch (const exception&) { cout << "Oczekiwano liczby calkowitej.\n"; }
        }

        string name;
        while (true) {
            cout << "Nazwa: "; getline(cin, name);
            if (!name.empty()) break;
            cout << "Nazwa nie moze byc pusta.\n";
        }

        double w;
        while (true) {
            cout << "Waga: ";
            string tmp; getline(cin, tmp);
            try { 
                w = stod(tmp); 
                if (w > 0) break; 
                cout << "Waga musi byc > 0.\n"; 
            }
            catch (const exception&) { cout << "Oczekiwano wartosci liczbowej.\n"; }
        }

        int a;
        while (true) {
            cout << "Ilosc: ";
            string tmp; getline(cin, tmp);
            try { 
                a = stoi(tmp); 
                if (a >= 0) break; 
                cout << "Ilosc nie moze byc ujemna.\n"; 
            }
            catch (const exception&) { cout << "Oczekiwano liczby calkowitej.\n"; }
        }

        unsigned long id = generateId();

        if (ch == 1) {
            int exp;
            while (true) {
                cout << "Waznosc: ";
                string tmp; getline(cin, tmp);
                try { exp = stoi(tmp); if (exp >= 1) break; cout << "Waznosc musi byc >= 1.\n"; }
                catch (const exception&) { cout << "Bledny typ.\n"; }
            }
            addProductDirect(new Food(id, name, w, a, exp));
        }
        else if (ch == 2) {
            int war;
            while (true) {
                cout << "Gwarancja: ";
                string tmp; getline(cin, tmp);
                try { war = stoi(tmp); if (war >= 0) break; cout << "Gwarancja >= 0.\n"; }
                catch (const exception&) { cout << "Bledny typ.\n"; }
            }
            addProductDirect(new Electronics(id, name, w, a, war));
        }
        else if (ch == 3) {
            string m, d;
            cout << "Material: "; getline(cin, m);
            cout << "Wymiary: "; getline(cin, d);
            addProductDirect(new Furniture(id, name, w, a, m, d));
        }
        else if (ch == 4) {
            string m;
            cout << "Material: "; getline(cin, m);
            addProductDirect(new Clothes(id, name, w, a, m));
        }
        else if (ch == 5) {
            string d;
            cout << "Opis: "; getline(cin, d);
            addProductDirect(new Other(id, name, w, a, d));
        }
        
        cout << "Dodano.\n";
    }

    /**
     * @brief Wyświetla wszystkie produkty znajdujące się na magazynie pogrupowane kategoriami.
     */
    void displayAll() {
        if (inventory.empty()) {
            cout << "Magazyn jest pusty.\n";
            return;
        }
        for (const auto& pair : inventory) {
            cout << "\n== " << pair.first << " ==\n";
            for (auto p : pair.second) {
                p->display();
            }
        }
    }

    /**
     * @brief Wyświetla zawartość tylko jednej, wybranej przez użytkownika kategorii.
     * @throw invalid_argument Jeśli użytkownik wprowadzi numer spoza dostępnych opcji.
     */
    void displayCategory() {
        if (inventory.empty()) {
            cout << "Magazyn jest pusty.\n";
            return;
        }

        cout << "\nDostepne kategorie:\n";
        int i = 1;
        list<string> keys;

        for (const auto& pair : inventory) {
            cout << i << ". " << pair.first << endl;
            keys.push_back(pair.first);
            i++;
        }

        cout << "Wybierz numer: ";
        string tmp;
        getline(cin, tmp);
        int choice = stoi(tmp);

        if (choice < 1 || choice > (int)keys.size()) {
            throw invalid_argument("Niepoprawny wybor kategorii");
        }

        auto it = keys.begin();
        advance(it, choice - 1);
        string selected = *it;
        cout << "\n== " << selected << " ==\n";
        for (auto p : inventory[selected]) {
            p->display();
        }
    }

    /** @brief Wrappuje menadżer plików by zapisać aktualny stan magazynu. */
    void save() { FileManager::save(inventory); }

    /** @brief Wrappuje menadżer plików by wczytać (i wcześniej wyczyścić) stan magazynu. */
    void load() {
        clearInventory();
        FileManager::load(inventory);
    }

    /**
     * @brief Główne menu magazynu pozwalające na wybranie akcji przez użytkownika.
     * @throw invalid_argument Jeżeli wybrana opcja jest nierozpoznana.
     */
    void menu() {
        cout << "\n1 Dodaj\n2 Wyswietl Wszystko\n3 Wyswietl Kategorie\n4 Zapisz\n5 Wczytaj\n6 Edytuj\n7 Wyjdz\n";
        string tmp;
        getline(cin, tmp);
        int choice = stoi(tmp);

        if (choice == 1) addProduct();
        else if (choice == 2) displayAll();
        else if (choice == 3) displayCategory();
        else if (choice == 4) save();
        else if (choice == 5) load();
        else if (choice == 6) editProduct();
        else if (choice == 7) exit(0);
        else throw invalid_argument("Niepoprawna opcja menu");
    }
};

/* ================= MAIN ================= */

/**
 * @brief Główna funkcja programu, uruchamiająca główną pętlę menu magazynu.
 * @return 0 po bezbłędnym zakończeniu (lub zamknięciu przez interfejs `exit()`).
 */
int main() {
    srand((unsigned)time(0));
    Warehouse w;

    while (true) {
        try {
            w.menu();
        }
        catch (const exception& e) {
            cout << "BLAD: Nieprawidlowe dane (" << e.what() << "). Operacja przerwana.\n";
        }
    }
}