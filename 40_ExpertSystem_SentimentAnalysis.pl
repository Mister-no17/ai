//40.	Implement an Expert system using PROLOG for Sentiment Analysis.
% ---------------- FACTS ----------------
% Each person has some "feeling words" in what they said.

has_word(john, happy).
has_word(john, excited).

has_word(alice, sad).
has_word(alice, tired).

has_word(rahul, angry).
has_word(rahul, frustrated).

has_word(maya, okay).
has_word(maya, normal).

% Which words are considered positive / negative

positive_word(happy).
positive_word(exited).
positive_word(good).
positive_word(love).

negative_word(sad).
negative_word(angry).
negative_word(bad).
negative_word(frustrated).
negative_word(hate).

% ---------------- RULES ----------------

% A person is POSITIVE if they have at least one positive word
% and no negative words.

sentiment(Person, positive) :-
    has_word(Person, W),
    positive_word(W),
    \+ (has_word(Person, W2), negative_word(W2)).

% A person is NEGATIVE if they have at least one negative word
% (we don’t care if they also have positive words for this simple system)

sentiment(Person, negative) :-
    has_word(Person, W),
    negative_word(W).

% If neither positive nor negative, we call it NEUTRAL

sentiment(Person, neutral) :-
    \+ sentiment(Person, positive),
    \+ sentiment(Person, negative).

% ---------------- ENTRY POINT ----------------
% Nicely print the result

analyze(Person) :-
    sentiment(Person, Sent),
    write(Person), write(' has a '), write(Sent), write(' sentiment.'), nl.
