#include "validation.hpp"
#include <iostream>
#include <string>

bool rejected_id(const std::string& value) {
    try { (void)parse_id(value); return false; }
    catch (const std::invalid_argument&) { return true; }
}

int main() {
    int failed = 0;
    auto check = [&](bool condition, const char* description) {
        std::cout << (condition ? "PASS " : "FAIL ") << description << '\n';
        if (!condition) ++failed;
    };
    check(parse_id("1001") == 1001, "valid ID");
    check(rejected_id("0"), "zero ID");
    check(rejected_id("-1"), "negative ID");
    check(rejected_id("1a"), "non-numeric ID");
    check(rejected_id("99999999999999999999"), "overflow ID");
    check(valid_text("Ali"), "valid name");
    check(!valid_text("   "), "blank name");
    check(valid_email("ali@school.edu"), "valid email");
    check(!valid_email("ali.school.edu"), "missing @");
    check(!valid_email("ali@school"), "missing domain suffix");
    return failed == 0 ? 0 : 1;
}
