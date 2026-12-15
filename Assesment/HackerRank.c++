# **1. Understand the problem**

A password is **WEAK** if ANY ONE of these conditions is true:

1. Its length is less than 6.
2. It contains any word from `common_words` as a substring.
3. It contains only digits (0–9).
4. It contains only uppercase letters (A–Z).
5. It contains only lowercase letters (a–z).

Otherwise, it is **STRONG**.

For example:

```
passwords = {
    "hellCkt23",
    "CCCTVcode",
    "12345678",
    "ABCDEFG",
    "abcdefg",
    "Abc123"
};

common_words = {
    "code",
    "HELLO"
};
```

Assuming common-word matching is case-insensitive:

| Password  | Reason                             | Result |
| --------- | ---------------------------------- | ------ |
| hellCkt23 | No matching word, mixed characters | STRONG |
| CCCTVcode | Contains "code"                    | WEAK   |
| 12345678  | Only digits                        | WEAK   |
| ABCDEFG   | Only uppercase                     | WEAK   |
| abcdefg   | Only lowercase                     | WEAK   |
| Abc123    | Length less than 6                 | WEAK   |

Output:

```
{
    "STRONG",
    "WEAK",
    "WEAK",
    "WEAK",
    "WEAK",
    "WEAK"
}
```

# **2. Correct C++ solution**



Recommended solution

HackerRank compatible



```
#include <bits/stdc++.h>
using namespace std;

vector<string> getPassword(
    vector<string> passwords,
    vector<string> common_words
) {
    vector<string> result;

    // Check each password independently
    for (string password : passwords) {

        bool weak = false;

        // Rule 1: Length less than 6
        if (password.length() < 6) {
            weak = true;
        }

        // Rule 2: Check common words
        string lowerPassword = password;

        transform(lowerPassword.begin(), lowerPassword.end(),
                  lowerPassword.begin(), ::tolower);

        for (string word : common_words) {

            string lowerWord = word;

            transform(lowerWord.begin(), lowerWord.end(),
                      lowerWord.begin(), ::tolower);

            if (lowerPassword.find(lowerWord) != string::npos) {
                weak = true;
                break;
            }
        }

        // Rule 3, 4, 5: Character classification
        bool allDigits = true;
        bool allUpper = true;
        bool allLower = true;

        for (char c : password) {

            if (c < '0' || c > '9')
                allDigits = false;

            if (c < 'A' || c > 'Z')
                allUpper = false;

            if (c < 'a' || c > 'z')
                allLower = false;
        }

        if (allDigits || allUpper || allLower) {
            weak = true;
        }

        // Store result for this password
        if (weak) {
            result.push_back("WEAK");
        }
        else {
            result.push_back("STRONG");
        }
    }

    return result;
}
```

# **3. Understand the important corrections**

Let's understand what might have gone wrong in your interview.

### **Mistake 1: Checking the length of the entire vector**

You need to check the length of each password, not the number of passwords.

Correct:

```
for (string password : passwords) {

    if (password.length() < 6) {
        weak = true;
    }

}
```

Here:

- `passwords.size()` = Number of passwords.
- `password.length()` = Length of the current password.

For example:

```
passwords = {"hello", "password123", "abc"};

passwords.size();    // 3

passwords[0].length(); // 5
passwords[1].length(); // 11
passwords[2].length(); // 3
```

### **Mistake 2: Checking uppercase, lowercase and digits**

This is probably the most important part.

Consider:

```
bool digit = true;
bool upper = true;
bool lower = true;

for (char c : password) {

    if (!isdigit(c))
        digit = false;

    if (!isupper(c))
        upper = false;

    if (!islower(c))
        lower = false;
}
```

This approach is logically correct for ordinary non-empty ASCII passwords.

But understand WHY we initialize all three as `true`.

Suppose:

```
password = "123456";
```

Initially:

```
digit = true;
upper = true;
lower = true;
```

After checking every character:

```
digit = true;
upper = false;
lower = false;
```

Therefore:

```
if (digit || upper || lower)
    weak = true;
```

The password is weak.

Now consider:

```
password = "Abc123";
```

After checking:

```
digit = false;
upper = false;
lower = false;
```

So it is not weak due to character classification.

**Important:** Use separate flags. Don't use one variable to check all three conditions.

I used explicit ASCII comparisons in the complete solution because they avoid character-classification issues with signed `char` values.

### **Mistake 3: Understanding&#x20;**`string::find()`

This is another important concept.

```
password.find(word)
```

It searches for a substring inside a string.

Example:

```
string password = "CCCTVcode";

password.find("code");
```

It returns the starting index of `"code"`.

If the word isn't found:

```
password.find("hello") == string::npos
```

Therefore:

```
if (password.find(word) != string::npos)
```

means the word exists inside the password.

**What is&#x20;**`string::npos`**?**

It is a special constant representing the position when a substring isn't found.

One more important detail: `find()` is case-sensitive by default.

```
"HELLO".find("hello"); // Not found
```

That's why I converted both strings to lowercase before searching. This assumes common-word matching is case-insensitive; if the assessment explicitly specifies case-sensitive matching, use the original strings instead.

### **Mistake 4: Returning a vector instead of a string**

Your function declaration says:

```
vector<string> getPassword(...)
```

That means the function must return a vector of strings.

Correct:

```
result.push_back("WEAK");

result.push_back("STRONG");

return result;
```

Incorrect:

```
return "WEAK";
```

Why?

Because `"WEAK"` is a string literal, whereas your function promises to return `vector<string>`.

This is likely the reason behind your compilation error:

> No viable conversion from return value type const char\* to vector