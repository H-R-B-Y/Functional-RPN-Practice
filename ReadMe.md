# Reverse Polish notation Calculator in different paradigms (as best as i can)

This project is an attempt to practice playing around with different paradigms and design patterns,
I feel like reverse polish notation calculator is a good project to play around with as its quite simple program.

## Attempt 1: Monadic return types

no comment, this was just getting used to the Result typing.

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

## Attempt 3: Pure Monadic Expression using the bind method and callable classes (failure)

I was not able to do a pure pure monadic expression implementation, but i got quite close, all mutations are kept to a minimum and contained within a single functions scope, theres probably ways I could have kept it clean, but to be honest I think from a learning perspective this is as far as I will push it this time. 

I am realising the cost of purity is boilerplate, creating functions and structures that contain just a single step of the process just to be collapsed back into another struct and so on and so forth. Its a cool idea for sure, and one day I would like to try a pure functional language or atleast a language that supports functional features better than c++98.



