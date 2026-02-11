# BIGINT - CHEAT SHEET

## Core: "RAC" (Reversed, Add with Carry)
Numbers stored **REVERSED**. Addition works left-to-right on reversed string naturally.

---

## Data
```cpp
std::string digits;  // REVERSED. "12345" stored as "54321"
```

---

## Constructors (Copy from Here)

### unsigned long constructor
```cpp
bigint::bigint(unsigned long n) {
    if (n == 0)
        digits = "0";
    else {
        while (n > 0) {
            digits.push_back((n % 10) + '0');  // Auto-reversed!
            n /= 10;
        }
    }
}
```

### String constructor
```cpp
bigint::bigint(const std::string& n) {
    // Validate digits
    for (size_t i = 0; i < n.length(); ++i) {
        if (n[i] < '0' || n[i] > '9') {
            digits = "0";
            return;
        }
    }
    if (n.empty()) {
        digits = "0";
        return;
    }
    digits = n;
    std::reverse(digits.begin(), digits.end());
    // REMOVE LEADING ZEROS
    while (digits.length() > 1 && digits[digits.length() - 1] == '0')
        digits.erase(digits.length() - 1);
    if (digits.empty())
        digits = "0";
}
```

### Copy & Assign
```cpp
bigint::bigint(const bigint& other) : digits(other.digits) {}

bigint& bigint::operator=(const bigint& other) {
    if (this != &other)
        digits = other.digits;
    return *this;
}
```

---

## operator+= (KEY OPERATION)
```cpp
bigint& bigint::operator+=(const bigint& other) {
    int carry = 0;
    std::string res;
    // Loop: mine OR theirs OR carry exists
    for (size_t i = 0; i < digits.length() || i < other.digits.length() || carry; ++i) {
        int d1 = i < digits.length() ? digits[i] - '0' : 0;
        int d2 = i < other.digits.length() ? other.digits[i] - '0' : 0;
        int sum = d1 + d2 + carry;
        res.push_back((sum % 10) + '0');  // Store ones digit
        carry = sum / 10;                 // Carry to next
    }
    digits = res;
    return *this;
}
```

### operator+
```cpp
bigint bigint::operator+(const bigint& other) const {
    return bigint(*this) += other;
}
```

---

## Comparison (LENGTH FIRST!)

### operator< (the base one)
```cpp
bool bigint::operator<(const bigint& other) const {
    // Check LENGTH first
    if (digits.length() != other.digits.length())
        return digits.length() < other.digits.length();
    
    // Same length: compare RIGHT-TO-LEFT
    for (int i = digits.length() - 1; i >= 0; --i) {
        if (digits[i] != other.digits[i])
            return digits[i] < other.digits[i];
    }
    return false;  // Equal
}
```

### Rest use the base operator<
```cpp
bool bigint::operator>(const bigint& other) const {
    return other < *this;
}

bool bigint::operator<=(const bigint& other) const {
    return !(other < *this);
}

bool bigint::operator>=(const bigint& other) const {
    return !(*this < other);
}

bool bigint::operator==(const bigint& other) const {
    return digits == other.digits;
}

bool bigint::operator!=(const bigint& other) const {
    return !(*this == other);
}
```

---

## Bit Shifts (Use bigint parameter, NOT unsigned int!)

### Shift Left (operator<<=)
```cpp
bigint& bigint::operator<<=(const bigint& other) {
    int n = to_int(other);  // Convert bigint to int first!
    if (digits != "0" && n > 0)
        digits.insert(0, n, '0');  // Insert n zeros at FRONT
    return *this;
}

bigint bigint::operator<<(const bigint& other) const {
    return bigint(*this) <<= other;
}
```

### Shift Right (operator>>=)
```cpp
bigint& bigint::operator>>=(const bigint& other) {
    int n = to_int(other);  // Convert bigint to int first!
    if (n > 0) {
        if ((size_t)n >= digits.length())
            digits = "0";
        else
            digits.erase(0, n);  // Erase n chars from FRONT
    }
    if (digits.empty())
        digits = "0";
    return *this;
}

bigint bigint::operator>>(const bigint& other) const {
    return bigint(*this) >>= other;
}
```

### Helper: to_int (convert bigint to int)
```cpp
int bigint::to_int(const bigint& other) const {
    std::string res = other.digits;
    std::reverse(res.begin(), res.end());  // Unreverse it
    return std::atoi(res.c_str());         // Convert to int
}
```

---

## Increment

### Prefix
```cpp
bigint& bigint::operator++() {
    return *this += bigint(1);
}
```

### Postfix
```cpp
bigint bigint::operator++(int) {
    bigint tmp = *this;
    ++(*this);
    return tmp;
}
```

---

## Print
```cpp
std::ostream& operator<<(std::ostream& os, const bigint& b) {
    for (int i = b.digits.length() - 1; i >= 0; --i)
        os << b.digits[i];  // Print reversed (right-to-left)
    return os;
}
```

---

## Memory Tricks

1. **Stored REVERSED:** "12345" → "54321"
2. **Addition loop:** `i < digits.length() || i < other.digits.length() || carry`
3. **Get digit or 0:** `i < size ? digits[i] - '0' : 0`
4. **Sum operations:**
   - Store digit: `sum % 10`
   - Carry next: `sum / 10`
5. **Comparison:** Length first, then RIGHT-TO-LEFT (index `length-1` is biggest)
6. **Shifts take bigint, NOT unsigned int!** Call `to_int()` first
7. **Shift left:** `insert(0, n, '0')` at front
8. **Shift right:** `erase(0, n)` from front
9. **Remove leading zeros:** Check `digits[length-1] == '0'` and `erase(length-1)`
10. **Print:** Loop backward from `length-1` to 0

---

## Gotchas to Remember

❌ **DON'T FORGET:** Shifts take `const bigint&`, not `unsigned int`  
❌ **Remove leading zeros** in string constructor after reversing  
❌ **Compare right-to-left:** `i = length-1` down to 0 (not forward!)  
❌ **Empty string after operations?** Set to "0"  
❌ **Erase and insert use position 0** (front of reversed string)  

---

## Go-To Code Flow

**For "Add two big integers"**
→ Use `operator+=` with carry loop

**For "Compare two big integers"**
→ Check length first, then loop right-to-left

**For "Shift right (divide by 10^n)"**
→ `operator>>=` with `to_int()` helper, then `erase(0, n)`

**For "Shift left (multiply by 10^n)"**
→ `operator<<=` with `to_int()` helper, then `insert(0, n, '0')`

**For "Print a bigint"**
→ Reverse-print: loop from `length-1` to 0

---

## Key Differences from Other Implementations

✓ **Shifts are `const bigint&` not `unsigned int`** (unique!)  
✓ **String constructor removes leading zeros** (must remember!)  
✓ **Uses `to_int()` helper** to convert shift amount  
✓ **Addition builds result string**, doesn't modify in place  

