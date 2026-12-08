
#include <iostream>
#include <string>
#include <unordered_map>
#include <chrono>
#include <thread>
#include <stdexcept>


/**
 * @brief Базовый класс исключений кэша.
 */
class CacheException : public std::runtime_error {
public:
    /**
     * @brief Создаёт исключение с сообщением.
     * @param message Сообщение об ошибке.
     */
    CacheException(const std::string& message)
        : std::runtime_error(message) {}
};

/**
 * @brief Исключение при пустом значении.
 */
class InvalidDataError : public CacheException {
public:
    /** @brief Создаёт исключение для пустого значения. */
    InvalidDataError()
        : CacheException("Empty value") {
    }
};

/**
 * @brief Исключение при отсутствии ключа.
 */
class KeyNotFoundError : public CacheException {
private:
    std::string key;

public:
    /**
     * @brief Создаёт исключение для отсутствующего ключа.
     * @param k Ключ, который не найден.
     */
    KeyNotFoundError(const std::string& k)
        : CacheException("Key not found"), key(k) {
    }

    /**
     * @brief Возвращает отсутствующий ключ.
     * @return Строка с ключом.
     */
    std::string getKey() const {
        return key;
    }
};

/**
 * @brief Исключение при истечении TTL записи.
 */
class CacheExpiredError : public CacheException {
private:
    std::string key;
    std::chrono::steady_clock::time_point expiredAt;

public:
    /**
     * @brief Создаёт исключение для просроченной записи.
     * @param k Ключ просроченной записи.
     * @param time Время истечения записи.
     */
    CacheExpiredError(
        const std::string& k,
        std::chrono::steady_clock::time_point time
    ) : CacheException("Cache expired"),
        key(k), expiredAt(time) {
    }

    /**
     * @brief Возвращает ключ просроченной записи.
     * @return Строка с ключом.
     */
    std::string getKey() const {
        return key;
    }

    /**
     * @brief Возвращает время истечения записи.
     * @return Момент истечения TTL.
     */
    std::chrono::steady_clock::time_point getExpiredAt() const {
        return expiredAt;
    }
};

/**
 * @brief Кэш строковых данных с ограниченным временем хранения.
 */
class MemoryCache {
private:
    /** @brief Данные одной записи кэша. */
    struct Entry {
        std::string value;
        std::chrono::steady_clock::time_point addedAt;
    };

    std::unordered_map<std::string, Entry> data;

    std::unordered_map<std::string,std::chrono::steady_clock::time_point> expiredKeys;
    std::chrono::seconds ttl;

public:
    /**
     * @brief Создаёт кэш с заданным TTL.
     * @param seconds Время жизни записи в секундах.
     * @throw std::invalid_argument Если TTL неположительный.
     */
    MemoryCache(int seconds = 60) : ttl(seconds) {
        if (seconds <= 0) {
            throw std::invalid_argument("Invalid TTL");
        }
    }

    /**
     * @brief Добавляет или обновляет запись.
     * @param key Ключ записи.
     * @param value Сохраняемое значение.
     * @throw InvalidDataError Если значение пустое.
     */
    void put(const std::string& key, const std::string& value) {
        if (key.empty()) {
            throw InvalidDataError();
        }

        if (value.empty()) {
            throw InvalidDataError();
        }

        data[key] = { value, std::chrono::steady_clock::now() };
        expiredKeys.erase(key);
    }

    /**
     * @brief Получает значение по ключу.
     * @param key Ключ записи.
     * @return Сохранённая строка.
     * @throw KeyNotFoundError Если ключ не найден.
     * @throw CacheExpiredError Если запись просрочена.
     */
    std::string get(const std::string& key) const {
        auto it = data.find(key);

        if (it == data.end()) {
            auto expired = expiredKeys.find(key);

            if (expired != expiredKeys.end()) {
                throw CacheExpiredError(key, expired->second);
            }

            throw KeyNotFoundError(key);
        }

        auto expiredAt = it->second.addedAt + ttl;

        if (std::chrono::steady_clock::now() >= expiredAt) {
            throw CacheExpiredError(key, expiredAt);
        }

        return it->second.value;
    }

    /**
     * @brief Удаляет запись по ключу.
     * @param key Ключ удаляемой записи.
     * @throw KeyNotFoundError Если ключ отсутствует.
     */
    void remove(const std::string& key) {
        if (data.erase(key) == 0) {
            throw KeyNotFoundError(key);
        }

        expiredKeys.erase(key);
    }

    /**
     * @brief Удаляет просроченные записи из кэша.
     * Сохраняет сведения об их истечении.
     */
    void cleanup() {
        auto now = std::chrono::steady_clock::now();

        for (auto it = data.begin(); it != data.end();) {
            auto expiredAt = it->second.addedAt + ttl;

            if (now >= expiredAt) {
                expiredKeys[it->first] = expiredAt;
                it = data.erase(it);
            }
            else {
                ++it;
            }
        }
    }
};


int main() {
    MemoryCache cache(2);


    try {
        cache.put("user", "Dasha");
        std::cout << cache.get("user") << '\n';
        
    }
    catch (const CacheException& error) {
        std::cout << error.what() << '\n';
    }

    try {
        cache.put("empty", "");
    }
    catch (const InvalidDataError& error) {
        std::cout << error.what() << '\n';
    }

 
    try {
        cache.get("unknown");
    }
    catch (const KeyNotFoundError& error) {
        std::cout << error.what()
            << ": " << error.getKey() << '\n';
    }

    try {
        cache.remove("unknown");
    }
    catch (const KeyNotFoundError& error) {
        std::cout << error.what() << '\n';
    }

  
    for (int i = 0; i < 3; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        cache.cleanup();
        
    }
    std::cout << "Cache cleanup completed\n";

    try {
        std::cout << cache.get("user") << '\n';
    }
    catch (const CacheExpiredError& error) {
        std::cout << error.what()
            << ": " << error.getKey() << '\n';
    }

    
    cache.put("user", "Anna");
    std::cout << cache.get("user") << '\n';

 
    return 0;
}
