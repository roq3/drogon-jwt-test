# Drogon JWT Test

Prosty projekt demonstracyjny wykorzystujący framework Drogon do tworzenia serwera HTTP z uwierzytelnianiem JWT (JSON Web Tokens).

## Opis

Projekt zawiera przykładową aplikację webową opartą na Drogonie, która implementuje podstawowe uwierzytelnianie JWT. Aplikacja udostępnia endpoint `/login`, który po podaniu prawidłowych danych logowania (username: "admin", password: "password") generuje token JWT.

## Funkcjonalności

- **Endpoint `/login`**: Akceptuje żądania POST z JSON zawierającym `username` i `password`.
- **Endpoint `/protected`**: Chroniony endpoint GET, który wymaga ważnego tokenu JWT w nagłówku `Authorization`.
- **Generowanie JWT**: Po pomyślnym uwierzytelnieniu zwraca token JWT w odpowiedzi JSON.
- **Obsługa błędów**: Zwraca odpowiednie kody błędów dla nieprawidłowych danych lub błędnego JSON.

## Wymagania

- C++17 lub nowszy
- CMake 3.5+
- Drogon framework
- OpenSSL
- ZLIB
- cpp-jwt (dołączony jako submoduł)
- nlohmann/json (dołączony jako submoduł)

## Budowanie

1. Sklonuj repozytorium wraz z submodułami:
   ```bash
   git clone --recursive https://github.com/your-repo/drogon-jwt-test.git
   cd drogon-jwt-test
   ```

2. Zbuduj projekt:
   ```bash
   ./manage.sh build
   ```

Alternatywnie, ręcznie:
```bash
mkdir build
cd build
cmake ..
make
```

## Uruchamianie

1. Uruchom aplikację:
   ```bash
   ./manage.sh run
   ```

Serwer będzie nasłuchiwał na porcie 5555.

Aby zatrzymać serwer:
```bash
./manage.sh stop
```

Alternatywnie, ręcznie:
```bash
cd build
./drogon-jwt-test &
# Aby zatrzymać: pkill drogon-jwt-test
```

## Skrypty pomocnicze

Projekt zawiera skrypt `manage.sh` ułatwiający zarządzanie aplikacją:

```bash
./manage.sh build    # Zbuduj projekt
./manage.sh run      # Uruchom serwer w tle
./manage.sh stop     # Zatrzymaj serwer
./manage.sh test     # Uruchom testy jednostkowe
./manage.sh clean    # Wyczyść katalog build
./manage.sh help     # Pokaż pomoc
```

## Testowanie

### Przygotowanie do testowania

1. Zbuduj projekt:
   ```bash
   ./manage.sh build
   ```

2. Uruchom serwer w tle:
   ```bash
   ./manage.sh run
   ```

3. Po zakończeniu testowania zatrzymaj serwer:
   ```bash
   ./manage.sh stop
   ```

**Uwaga**: Niektóre przykłady testowania wymagają narzędzia `jq` do parsowania JSON. Zainstaluj je jeśli nie masz:
```bash
# macOS
brew install jq

# Ubuntu/Debian
sudo apt install jq
```

### Testowanie endpointów z curl

#### 1. Pomyślne logowanie (uzyskaj token)
```bash
curl -X POST http://localhost:5555/login \
  -H "Content-Type: application/json" \
  -d '{"username":"admin","password":"password"}'
```

Odpowiedź powinna zawierać token JWT:
```json
{"token":"eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9..."}
```

#### 2. Dostęp do chronionych danych z prawidłowym tokenem
```bash
# Uzyskaj token
TOKEN=$(curl -s -X POST http://localhost:5555/login \
  -H "Content-Type: application/json" \
  -d '{"username":"admin","password":"password"}' | jq -r '.token')

# Użyj tokenu do dostępu
curl -X GET http://localhost:5555/protected \
  -H "Authorization: Bearer $TOKEN"
```

Odpowiedź powinna zawierać chronione dane:
```json
{
  "message": "Access granted to protected data",
  "user": "admin",
  "data": "This is sensitive information"
}
```

#### 3. Próba dostępu bez tokenu (401 Unauthorized)
```bash
curl -X GET http://localhost:5555/protected
```

Odpowiedź: `Missing or invalid Authorization header`

#### 4. Próba dostępu z nieprawidłowym tokenem (401 Unauthorized)
```bash
curl -X GET http://localhost:5555/protected \
  -H "Authorization: Bearer invalid_token"
```

Odpowiedź: `Invalid or expired token`

#### 5. Próba dostępu z nieprawidłowym formatem nagłówka (401 Unauthorized)
```bash
curl -X GET http://localhost:5555/protected \
  -H "Authorization: invalid_format"
```

Odpowiedź: `Missing or invalid Authorization header`

#### 6. Nieprawidłowe dane logowania (401 Unauthorized)
```bash
curl -X POST http://localhost:5555/login \
  -H "Content-Type: application/json" \
  -d '{"username":"wrong","password":"wrong"}'
```

Odpowiedź: `Invalid credentials`

#### 7. Nieprawidłowy JSON w żądaniu (400 Bad Request)
```bash
curl -X POST http://localhost:5555/login \
  -H "Content-Type: application/json" \
  -d 'invalid json'
```

Odpowiedź: `Invalid JSON`

### Automatyczne testowanie

Projekt zawiera skrypt do automatycznego testowania wszystkich scenariuszy:

```bash
#!/bin/bash
# test_all.sh - automatyczne testowanie wszystkich endpointów

echo "=== Starting automated tests ==="

# Start server
./manage.sh run
sleep 2

# Test 1: Valid login
echo "Test 1: Valid login"
RESPONSE=$(curl -s -X POST http://localhost:5555/login \
  -H "Content-Type: application/json" \
  -d '{"username":"admin","password":"password"}')

if echo "$RESPONSE" | grep -q "token"; then
    echo "✓ Login successful"
    TOKEN=$(echo "$RESPONSE" | jq -r '.token')
else
    echo "✗ Login failed"
    exit 1
fi

# Test 2: Access protected with valid token
echo "Test 2: Access protected with valid token"
RESPONSE=$(curl -s -X GET http://localhost:5555/protected \
  -H "Authorization: Bearer $TOKEN")

if echo "$RESPONSE" | grep -q "Access granted"; then
    echo "✓ Protected access successful"
else
    echo "✗ Protected access failed"
fi

# Test 3: Access protected without token
echo "Test 3: Access protected without token"
RESPONSE=$(curl -s -X GET http://localhost:5555/protected)

if echo "$RESPONSE" | grep -q "Missing or invalid"; then
    echo "✓ Correctly rejected without token"
else
    echo "✗ Should have rejected without token"
fi

# Test 4: Invalid credentials
echo "Test 4: Invalid credentials"
RESPONSE=$(curl -s -X POST http://localhost:5555/login \
  -H "Content-Type: application/json" \
  -d '{"username":"wrong","password":"wrong"}')

if echo "$RESPONSE" | grep -q "Invalid credentials"; then
    echo "✓ Correctly rejected invalid credentials"
else
    echo "✗ Should have rejected invalid credentials"
fi

# Stop server
./manage.sh stop

echo "=== Tests completed ==="
```

### Uruchamianie testów jednostkowych

Aby uruchomić testy JWT:

```bash
./manage.sh test
```

lub bezpośrednio:

```bash
cd build && make test
```

## Struktura projektu

- `main.cc`: Punkt wejścia aplikacji, inicjalizuje Drogon i ładuje konfigurację.
- `controllers/LoginCtrl.h/.cc`: Kontroler obsługujący endpoint `/login`.
- `controllers/ProtectedCtrl.h/.cc`: Kontroler obsługujący chroniony endpoint `/protected`.
- `plugins/JWT.h/.cc`: Implementacja klasy JWTimpl do kodowania i dekodowania tokenów.
- `plugins/JWTplugin.h/.cc`: Plugin Drogon dla JWT.
- `config.json`: Konfiguracja serwera Drogon, zawierająca ustawienia listenerów, kontrolerów i pluginów.
- `CMakeLists.txt`: Plik konfiguracyjny CMake dla budowania projektu.
- `manage.sh`: Skrypt do zarządzania projektem (budowanie, uruchamianie, testowanie).
- `test/`: Katalog z testami jednostkowymi.

## Opis przykładowego kontrolera

### LoginCtrl

Kontroler `LoginCtrl` obsługuje endpoint `/login` i demonstruje podstawowe użycie JWT w aplikacji Drogon.

#### Metoda `login`

- **Metoda HTTP**: POST
- **Ścieżka**: `/login`
- **Parametry wejściowe**: JSON z polami `username` i `password`
- **Logika**:
  1. Parsuje ciało żądania jako JSON.
  2. Sprawdza, czy JSON jest prawidłowy.
  3. Weryfikuje dane logowania (hardkodowane: admin/password).
  4. Jeśli uwierzytelnienie się powiedzie, generuje token JWT z payload zawierającym `username` i `exp` (czas wygaśnięcia).
  5. Zwraca token w odpowiedzi JSON.
- **Odpowiedzi**:
  - 200 OK: JSON z tokenem JWT
  - 400 Bad Request: Nieprawidłowy JSON
  - 401 Unauthorized: Nieprawidłowe dane logowania

#### Metoda `getData`

- **Metoda HTTP**: GET
- **Ścieżka**: `/protected`
- **Parametry wejściowe**: Nagłówek `Authorization` z tokenem JWT w formacie `Bearer <token>`
- **Logika**:
  1. Sprawdza obecność i format nagłówka `Authorization`.
  2. Wyciąga token JWT z nagłówka.
  3. Dekoduje i weryfikuje token przy użyciu JWTimpl.
  4. Jeśli token jest ważny, zwraca chronione dane JSON zawierające informacje o użytkowniku.
- **Odpowiedzi**:
  - 200 OK: JSON z chronionymi danymi
  - 401 Unauthorized: Brak lub nieprawidłowy nagłówek Authorization, nieważny token

#### Przykład użycia w kodzie

```cpp
void ProtectedCtrl::getData(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback) {
    // Sprawdź nagłówek Authorization
    auto authHeader = req->getHeader("Authorization");
    if (authHeader.empty() || !authHeader.starts_with("Bearer ")) {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k401Unauthorized);
        resp->setBody("Missing or invalid Authorization header");
        callback(resp);
        return;
    }

    // Wyciągnij token
    std::string token = authHeader.substr(7);

    // Zdekoduj token
    JWTimpl jwt("secret");
    try {
        auto decoded = jwt.decode(token);
        auto payload = decoded.payload();
        std::string username = std::string(payload.at("username"));

        // Zwróć chronione dane
        Json::Value respJson;
        respJson["message"] = "Access granted to protected data";
        respJson["user"] = username;
        respJson["data"] = "This is sensitive information";

        auto resp = HttpResponse::newHttpJsonResponse(respJson);
        callback(resp);
    } catch (const std::exception& e) {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k401Unauthorized);
        resp->setBody("Invalid or expired token");
        callback(resp);
    }
}
```

## Konfiguracja

Plik `config.json` zawiera konfigurację Drogon:

- **listeners**: Ustawienia serwera (adres, port, HTTPS)
- **simple_controllers_map**: Mapowanie ścieżek na kontrolery
- **plugins**: Konfiguracja pluginów (np. JWT z sekretem)

## Zależności

- **Drogon**: Główny framework webowy
- **cpp-jwt**: Biblioteka do obsługi JWT
- **nlohmann/json**: Biblioteka JSON dla C++
- **OpenSSL**: Wymagane dla HMAC w JWT
- **ZLIB**: Używane przez Drogon do kompresji HTTP

## Licencja

Projekt jest przykładowy i może być używany zgodnie z warunkami licencji MIT.