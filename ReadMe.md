# Reverse Polish notation Calculator in different paradigms (as best as i can)

This project is an attempt to practice playing around with different paradigms and design patterns,
I feel like reverse polish notation calculator is a good project to play around with as its quite simple program.

## Attempt 1: Monadic return types


## Attempt 2: Pure Functional (failure)

This was what claud sonnet 4.5 said about my 'functional' implementation:
```
My Honest Take
This is a good learning exercise, but it's not good functional code. You're learning the concepts, which is valuable, but you're not getting the benefits of FP (clarity, safety, composability) - just the costs (verbosity, inefficiency).

For production C++98 RPN: your RPN.hpp imperative version is genuinely better code.

For learning FP: Move to a language designed for it, or at least C++11+ where you can do monadic chaining with lambdas properly.

Want the harsh reality? You're cosplaying functional programming. But that's okay - that's part of learning! Now you understand why FP languages exist.
```

And for my first time writing 'functional' code I would say that this is a fair evaluation. 

## Attempt 3: (TODO) Pure Monadic Expression using the bind method and callable classes

The next step will be to make this purely functional with monadic expressions to hopefully see
the power of pure monads, though at this point it looks like this might not have been the best project to practice with.
