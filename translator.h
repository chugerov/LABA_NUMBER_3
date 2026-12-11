#ifndef __TRANSLATOR_H__
#define __TRANSLATOR_H__

#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <cctype>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_STACK_SIZE  = 1000000;
const int MAX_QUEUE_SIZE  = 1000000;

// =================== TVector ===================
template<typename T>
class TVector
{
protected:
    size_t sz;
    T* pMem;
public:
    TVector(size_t size = 1) : sz(size)
    {
        if (sz == 0 || sz > static_cast<size_t>(MAX_VECTOR_SIZE))
            throw out_of_range("Vector size out of range");
        pMem = new T[sz]{};
    }
    TVector(const TVector& v) : sz(v.sz)
    {
        pMem = new T[sz];
        for (size_t i = 0; i < sz; ++i) pMem[i] = v.pMem[i];
    }
    TVector(TVector&& v) noexcept : sz(v.sz), pMem(v.pMem) { v.sz = 0; v.pMem = nullptr; }
    ~TVector() { delete[] pMem; }

    TVector& operator=(const TVector& v)
    {
        if (this != &v)
        {
            delete[] pMem;
            sz = v.sz;
            pMem = new T[sz];
            for (size_t i = 0; i < sz; ++i) pMem[i] = v.pMem[i];
        }
        return *this;
    }
    TVector& operator=(TVector&& v) noexcept
    {
        if (this != &v)
        {
            delete[] pMem;
            sz = v.sz; pMem = v.pMem;
            v.sz = 0; v.pMem = nullptr;
        }
        return *this;
    }

    size_t size() const noexcept { return sz; }

    T& operator[](size_t ind)
    { if (ind >= sz) throw out_of_range("Index out of range"); return pMem[ind]; }
    const T& operator[](size_t ind) const
    { if (ind >= sz) throw out_of_range("Index out of range"); return pMem[ind]; }
    T& at(size_t ind) { return (*this)[ind]; }
    const T& at(size_t ind) const { return (*this)[ind]; }

    bool operator==(const TVector& v) const noexcept
    {
        if (sz != v.sz) return false;
        for (size_t i = 0; i < sz; ++i) if (pMem[i] != v.pMem[i]) return false;
        return true;
    }
    bool operator!=(const TVector& v) const noexcept { return !(*this == v); }

    friend ostream& operator<<(ostream& os, const TVector& v)
    { for (size_t i = 0; i < v.sz; ++i) os << v.pMem[i] << ' '; return os; }
    friend istream& operator>>(istream& is, TVector& v)
    { for (size_t i = 0; i < v.sz; ++i) is >> v.pMem[i]; return is; }
};

// =================== TStack (на основе TVector) ===================
template<typename T>
class TStack
{
protected:
    TVector<T> data;
    size_t topIdx;
    size_t capacity;
public:
    TStack(size_t cap = 16) : data(cap), topIdx(0), capacity(cap)
    {
        if (cap == 0 || cap > static_cast<size_t>(MAX_STACK_SIZE))
            throw out_of_range("Stack capacity out of range");
    }
    TStack(const TStack& s) : data(s.data), topIdx(s.topIdx), capacity(s.capacity) {}
    TStack(TStack&& s) noexcept : data(std::move(s.data)), topIdx(s.topIdx), capacity(s.capacity)
    { s.topIdx = 0; }
    TStack& operator=(const TStack& s)
    {
        if (this != &s) { data = s.data; topIdx = s.topIdx; capacity = s.capacity; }
        return *this;
    }
    TStack& operator=(TStack&& s) noexcept
    {
        if (this != &s)
        {
            data = std::move(s.data); topIdx = s.topIdx; capacity = s.capacity;
            s.topIdx = 0;
        }
        return *this;
    }

    bool isEmpty() const noexcept { return topIdx == 0; }
    bool isFull()  const noexcept { return topIdx == capacity; }
    size_t size()  const noexcept { return topIdx; }
    size_t max_size() const noexcept { return capacity; }

    void push(const T& val)
    {
        if (isFull()) throw overflow_error("Stack overflow");
        data[topIdx++] = val;
    }
    T pop()
    {
        if (isEmpty()) throw underflow_error("Stack underflow");
        return data[--topIdx];
    }
    T peek() const
    {
        if (isEmpty()) throw underflow_error("Stack is empty");
        return data[topIdx - 1];
    }
    void clear() noexcept { topIdx = 0; }

    bool operator==(const TStack& s) const noexcept
    {
        if (topIdx != s.topIdx) return false;
        for (size_t i = 0; i < topIdx; ++i) if (data[i] != s.data[i]) return false;
        return true;
    }
    bool operator!=(const TStack& s) const noexcept { return !(*this == s); }

    friend ostream& operator<<(ostream& os, const TStack& s)
    { for (size_t i = 0; i < s.topIdx; ++i) os << s.data[i] << ' '; return os; }
};

// =================== TQueue (циклический буфер на двух стеках) ===================
template<typename T>
class TQueue
{
protected:
    mutable TStack<T> inStack;
    mutable TStack<T> outStack;
    size_t capacity;
    size_t count;
public:
    TQueue(size_t cap = 16) : inStack(cap), outStack(cap), capacity(cap), count(0)
    {
        if (cap == 0 || cap > static_cast<size_t>(MAX_QUEUE_SIZE))
            throw out_of_range("Queue capacity out of range");
    }
    TQueue(const TQueue& q)
        : inStack(q.inStack), outStack(q.outStack), capacity(q.capacity), count(q.count) {}
    TQueue& operator=(const TQueue& q)
    {
        if (this != &q)
        {
            inStack = q.inStack; outStack = q.outStack;
            capacity = q.capacity; count = q.count;
        }
        return *this;
    }

    bool isEmpty() const noexcept { return count == 0; }
    bool isFull()  const noexcept { return count == capacity; }
    size_t size()  const noexcept { return count; }
    size_t max_size() const noexcept { return capacity; }

    void enqueue(const T& val)
    {
        if (isFull()) throw overflow_error("Queue overflow");
        inStack.push(val);
        ++count;
    }
    T dequeue()
    {
        if (isEmpty()) throw underflow_error("Queue is empty");
        transferIfNeeded();
        --count;
        return outStack.pop();
    }
    T peek() const
    {
        if (isEmpty()) throw underflow_error("Queue is empty");
        transferIfNeeded();
        return outStack.peek();
    }
    void clear() { inStack.clear(); outStack.clear(); count = 0; }

    bool operator==(const TQueue& q) const
    {
        if (count != q.count) return false;
        // Сравниваем через временную копию
        TQueue a(*this), b(q);
        for (size_t i = 0; i < count; ++i)
            if (a.dequeue() != b.dequeue()) return false;
        return true;
    }
    bool operator!=(const TQueue& q) const { return !(*this == q); }

private:
    void transferIfNeeded() const
    {
        if (outStack.isEmpty())
            while (!inStack.isEmpty())
                outStack.push(inStack.pop());
    }
};

// =================== TTranslator ===================
class TTranslator
{
public:
    // Перевод инфиксной формы в постфиксную (ОПЗ)
    static string infixToPostfix(const string& expr)
    {
        TQueue<string> output;
        TStack<char> ops;
        vector<string> tokens = tokenize(expr);

        for (size_t i = 0; i < tokens.size(); ++i)
        {
            const string& tk = tokens[i];
            if (isOperand(tk))
            {
                output.enqueue(tk);
            }
            else if (tk == "(")
            {
                ops.push('(');
            }
            else if (tk == ")")
            {
                while (!ops.isEmpty() && ops.peek() != '(')
                    output.enqueue(string(1, ops.pop()));
                if (ops.isEmpty())
                    throw invalid_argument("Mismatched parentheses");
                ops.pop(); // убрать '('
            }
            else // оператор
            {
                char cur = tk[0];
                while (!ops.isEmpty() && ops.peek() != '('
                       && precedence(ops.peek()) >= precedence(cur))
                {
                    output.enqueue(string(1, ops.pop()));
                }
                ops.push(cur);
            }
        }
        while (!ops.isEmpty())
        {
            char op = ops.pop();
            if (op == '(' || op == ')')
                throw invalid_argument("Mismatched parentheses");
            output.enqueue(string(1, op));
        }

        string result;
        while (!output.isEmpty())
        {
            if (!result.empty()) result += ' ';
            result += output.dequeue();
        }
        return result;
    }

    // Вычисление постфиксного выражения
    static double evaluate(const string& postfix, const map<char, double>& vars = {})
    {
        TStack<double> st(postfix.size() + 1);
        istringstream iss(postfix);
        string tk;
        while (iss >> tk)
        {
            if (tk.size() == 1 && isOperator(tk[0]))
            {
                if (st.size() < 2)
                    throw invalid_argument("Invalid postfix expression");
                double b = st.pop();
                double a = st.pop();
                st.push(apply(tk[0], a, b));
            }
            else
            {
                st.push(toNumber(tk, vars));
            }
        }
        if (st.size() != 1)
            throw invalid_argument("Invalid postfix expression");
        return st.pop();
    }

    // Проверка корректности выражения
    static bool isValid(const string& expr)
    {
        try { infixToPostfix(expr); return true; }
        catch (...) { return false; }
    }

private:
    static int precedence(char op)
    {
        switch (op) {
            case '+': case '-': return 2;
            case '*': case '/': return 3;
            case '^': return 4;
            case '(': return 1;
        }
        return 0;
    }
    static bool isOperator(char c)
    { return c == '+' || c == '-' || c == '*' || c == '/' || c == '^'; }
    static bool isOperand(const string& tk)
    {
        if (tk.empty()) return false;
        if (tk == "(" || tk == ")") return false;
        if (tk.size() == 1 && isOperator(tk[0])) return false;
        return true;
    }
    static double apply(char op, double a, double b)
    {
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/':
                if (b == 0.0) throw domain_error("Division by zero");
                return a / b;
            case '^': {
                double r = 1.0;
                int n = static_cast<int>(b);
                for (int i = 0; i < n; ++i) r *= a;
                return r;
            }
        }
        throw invalid_argument("Unknown operator");
    }
    static double toNumber(const string& tk, const map<char, double>& vars)
    {
        if (tk.size() == 1 && isalpha(static_cast<unsigned char>(tk[0])))
        {
            map<char, double>::const_iterator it = vars.find(tk[0]);
            if (it == vars.end())
                throw invalid_argument("Undefined variable: " + tk);
            return it->second;
        }
        istringstream iss(tk);
        double v;
        if (!(iss >> v)) throw invalid_argument("Invalid number: " + tk);
        return v;
    }
    static vector<string> tokenize(const string& s)
    {
        vector<string> out;
        size_t i = 0;
        while (i < s.size())
        {
            char c = s[i];
            if (isspace(static_cast<unsigned char>(c))) { ++i; continue; }
            if (isdigit(static_cast<unsigned char>(c)) || c == '.')
            {
                string num;
                while (i < s.size() && (isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.'))
                    num += s[i++];
                out.push_back(num);
            }
            else if (isalpha(static_cast<unsigned char>(c)))
            {
                out.push_back(string(1, c));
                ++i;
            }
            else if (isOperator(c) || c == '(' || c == ')')
            {
                out.push_back(string(1, c));
                ++i;
            }
            else
            {
                throw invalid_argument(string("Unexpected character: ") + c);
            }
        }
        if (out.empty()) throw invalid_argument("Empty expression");
        return out;
    }
};

#endif
