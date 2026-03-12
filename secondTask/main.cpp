#include <iostream>
#include <map>
#include <string>

class VeryHeavyDatabase {
    public:
        [[nodiscard]] std::string GetData(const std::string &key) const noexcept {
            return "Very Big Data String: " + key;
        }
};

class OneShotDB : public VeryHeavyDatabase {
    public:
        explicit OneShotDB(VeryHeavyDatabase *real_object, size_t shots = 1) noexcept {
            shots_count   = shots;
            read_database = real_object;
        }

        [[nodiscard]] std::string GetData(const std::string &key) const noexcept {
            if (shots_count != 0) {
                --shots_count;
                return read_database->GetData(key);
            }
            return "error";
        }

    private:
        static size_t      shots_count;
        VeryHeavyDatabase *read_database;
};

size_t OneShotDB::shots_count = 0;

class CacheProxyDB : VeryHeavyDatabase {
    public:
        explicit CacheProxyDB(VeryHeavyDatabase *real_object) : real_db_(real_object) {
        }

        std::string GetData(const std::string &key) noexcept {
            if (cache_.find(key) == cache_.end()) {
                std::cout << "Get from real object\n";
                cache_[key] = real_db_->GetData(key);
            } else {
                std::cout << "Get from cache\n";
            }
            return cache_.at(key);
        }

    private:
        std::map<std::string, std::string> cache_;
        VeryHeavyDatabase *                real_db_;
};

class TestDB : VeryHeavyDatabase {
    public:
        explicit TestDB(VeryHeavyDatabase *real_object) : real_db_(real_object) {
        }

        std::string GetData(const std::string &key) noexcept {
            return "test_data\n";
        }

    private:
        VeryHeavyDatabase *real_db_;
};

int main() {
    const auto real_db  = new VeryHeavyDatabase();
    const auto limit_db = new OneShotDB(real_db, 2);
    std::cout << limit_db->GetData("key") << std::endl;
    std::cout << limit_db->GetData("key") << std::endl;
    std::cout << limit_db->GetData("key") << std::endl;
    delete limit_db;
    delete real_db;
}
