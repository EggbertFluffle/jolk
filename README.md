# The Jolk Programming Language

The jolk programming language is just for fun and is almost certainly useless. I'm combining features and syntax from several languages I have used before, with most of the inspiration coming from Lua. I'm thinking of having the features mentioned below:

I have come up with some w philosophical takes that I want to weave into the language, most of which I enjoy very much from other languages. Additionally, this is more of a pet project and taste of language creation.

## Everything is an expression

This is similar to what Rust, Zig and all of FP (from what I understand) do. This means the usual suspects, conditionals, function definitions, 

# Backus-Naur Form

```bnf
    expression  ::= literal
                    | unary
                    | binary
                    | grouping ;

    literal     ::= NUMBER | STRING | "true" | "false" | "nil" ;
    grouping    ::= "(" expression ")"
    unary       ::= ( "!" | "-" | "~" ) expression ;
    binary      ::= expression operator expression
    operator    ::= "==" | "!=" | "<" | "<=" | ">" | ">="
                    | "+"  | "-"  | "*" | "**" | "/" | "&"
                    | "|" | "%" ;
```
