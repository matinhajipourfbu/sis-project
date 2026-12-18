#include "validation.hpp"
#include <pqxx/pqxx>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>

using Options = std::map<std::string, std::string>;

void usage() {
    std::cout << "Student Information System\n"
        << "  sis add --id ID --name NAME --surname SURNAME --dept DEPT --email EMAIL\n"
        << "  sis list\n"
        << "  sis update --id ID [--name NAME] [--surname SURNAME] [--dept DEPT] [--email EMAIL]\n"
        << "  sis delete --id ID\n";
}

std::string env_required(const char* name) {
    const char* value = std::getenv(name);
    if (!value || !*value) throw std::runtime_error(std::string("Missing environment variable: ") + name);
    return value;
}

std::string conn_quote(const std::string& value) {
    std::string result = "'";
    for (char c : value) {
        if (c == '\\' || c == '\'') result += '\\';
        result += c;
    }
    return result + "'";
}

std::string connection_string() {
    return "host=" + conn_quote(env_required("DB_HOST"))
        + " port=" + conn_quote(env_required("DB_PORT"))
        + " dbname=" + conn_quote(env_required("POSTGRES_DB"))
        + " user=" + conn_quote(env_required("POSTGRES_USER"))
        + " password=" + conn_quote(env_required("POSTGRES_PASSWORD"))
        + " connect_timeout=5";
}

Options parse_options(int argc, char* argv[], const std::set<std::string>& allowed) {
    Options result;
    for (int i = 2; i < argc; i += 2) {
        std::string key = argv[i];
        if (!allowed.count(key) || i + 1 >= argc || result.count(key))
            throw std::invalid_argument("Invalid, duplicate or incomplete option: " + key);
        result[key] = argv[i + 1];
    }
    return result;
}

std::string required(const Options& opts, const std::string& key) {
    auto found = opts.find(key);
    if (found == opts.end()) throw std::invalid_argument("Missing option: " + key);
    return found->second;
}

std::string optional(const Options& opts, const std::string& key) {
    auto found = opts.find(key);
    return found == opts.end() ? "" : found->second;
}

void validate_fields(const Options& opts) {
    for (const auto& [key, val] : opts) {
        if (key == "--id") (void)parse_id(val);
        else if (key == "--email") {
            if (!valid_email(val)) throw std::invalid_argument("Invalid email address");
        } else if (!valid_text(val)) throw std::invalid_argument("Invalid field: " + key);
    }
}

void create_schema(pqxx::work& tx) {
    tx.exec(R"(CREATE TABLE IF NOT EXISTS students (
        id INTEGER PRIMARY KEY CHECK (id > 0),
        name VARCHAR(100) NOT NULL,
        surname VARCHAR(100) NOT NULL,
        department VARCHAR(100) NOT NULL,
        email VARCHAR(254) NOT NULL
    ))");
}

int main(int argc, char* argv[]) {
    if (argc == 1 || std::string(argv[1]) == "--help") {
        usage();
        return 0;
    }

    const std::string command = argv[1];
    try {
        std::set<std::string> allowed;
        if (command == "add" || command == "update")
            allowed = {"--id", "--name", "--surname", "--dept", "--email"};
        else if (command == "delete") allowed = {"--id"};
        else if (command != "list") throw std::invalid_argument("Unknown command: " + command);

        auto opts = parse_options(argc, argv, allowed);
        validate_fields(opts);
        int id = 0;
        if (command != "list") id = parse_id(required(opts, "--id"));
        if (command == "add") {
            for (const std::string key : {"--name", "--surname", "--dept", "--email"})
                (void)required(opts, key);
        }
        if (command == "update" && opts.size() < 2)
            throw std::invalid_argument("Update needs at least one field besides ID");

        pqxx::connection db(connection_string());
        pqxx::work tx(db);
        create_schema(tx);

        if (command == "add") {
            tx.exec_params("INSERT INTO students (id,name,surname,department,email) VALUES ($1,$2,$3,$4,$5)",
                id, required(opts, "--name"), required(opts, "--surname"),
                required(opts, "--dept"), required(opts, "--email"));
        } else if (command == "update") {
            auto rows = tx.exec_params(
                "UPDATE students SET name=COALESCE(NULLIF($2,''),name), surname=COALESCE(NULLIF($3,''),surname), "
                "department=COALESCE(NULLIF($4,''),department), email=COALESCE(NULLIF($5,''),email) WHERE id=$1",
                id, optional(opts, "--name"), optional(opts, "--surname"),
                optional(opts, "--dept"), optional(opts, "--email"));
            if (rows.affected_rows() == 0) throw std::runtime_error("Student not found");
        } else if (command == "delete") {
            auto rows = tx.exec_params("DELETE FROM students WHERE id=$1", id);
            if (rows.affected_rows() == 0) throw std::runtime_error("Student not found");
        } else {
            auto rows = tx.exec("SELECT id,name,surname,department,email FROM students ORDER BY id");
            std::cout << "ID\tNAME\tSURNAME\tDEPARTMENT\tEMAIL\n";
            for (const auto& row : rows) {
                bool first = true;
                for (const auto& field : row) {
                    if (!first) std::cout << '\t';
                    std::cout << field.c_str();
                    first = false;
                }
                std::cout << '\n';
            }
        }

        tx.commit();
        std::clog << "[INFO] " << command << " completed\n";
        if (command != "list") std::cout << "Success: " << command << " student " << id << '\n';
        return 0;
    } catch (const pqxx::unique_violation&) {
        std::cerr << "[ERROR] Student ID already exists; transaction rolled back\n";
    } catch (const std::exception& ex) {
        std::cerr << "[ERROR] " << ex.what() << '\n';
    }
    return 1;
}
