# Grammatic of my differentia

Will complete next time in lang


```

G     ::= INIT FUNC

INIT  ::= init ASS+ close
ASS   ::= VAR=EXPR;
FUNC  ::= EXPR$

EXPR  ::= TERM3 {[+-] TERM3}*
TERM3 ::= TERM2 {[*/] TERM2}*
TERM2 ::= TERM1 {^ TERM1}*
TERM1 ::= (EXPR) | NUM | VAR
NUM   ::= [0-9]+
VAR   ::= [A-Z_a-z]+
```

# The example of code for my diff programm

```
init
    x=1;
    y=x;
    z=2+9*8;
    w=z-1;
close
(x+y)*(2-y)+3$
```
# Example of output

$
x=1, y=1, z=74, w=73\\
\frac{\partial f}{\partial x} = (2-y)\\
\frac{\partial f}{\partial y} = (2-y)-(x+y)\\
\frac{\partial f}{\partial z} = 0\\
\frac{\partial f}{\partial x} = 0\\
df = dx-dy
$


Enjoy it! :)