//38.	Implement an Expert system using PROLOG for Family Tree. 

39.	Implement an Expert system using PROLOG for Disease classification. 

% ==============================
%  FAMILY TREE EXPERT SYSTEM
% ==============================

% ---------- FACTS ----------
% Gender
male(john).
male(raj).
male(aman).
male(rohan).
male(aarav).

female(mary).
female(seema).
female(isha).
female(riya).
female(ananya).

% parent(Parent, Child).
parent(john, raj).
parent(mary, raj).

parent(john, isha).
parent(mary, isha).

parent(raj, aman).
parent(seema, aman).

parent(raj, riya).
parent(seema, riya).

parent(isha, rohan).
parent(aarav, rohan).

parent(isha, ananya).
parent(aarav, ananya).

% ---------- RULES (Knowledge Base) ----------

% father(Father, Child)
father(F, C) :-
    male(F),
    parent(F, C).

% mother(Mother, Child)
mother(M, C) :-
    female(M),
    parent(M, C).

% sibling(X, Y) : X and Y share at least one parent and are not the same person
sibling(X, Y) :-
    parent(P, X),
    parent(P, Y),
    X \= Y.

% brother(Brother, Person)
brother(B, P) :-
    male(B),
    sibling(B, P).

% sister(Sister, Person)
sister(S, P) :-
    female(S),
    sibling(S, P).

% grandparent(GP, Child)
grandparent(GP, C) :-
    parent(GP, P),
    parent(P, C).

% grandfather(GF, Child)
grandfather(GF, C) :-
    male(GF),
    grandparent(GF, C).

% grandmother(GM, Child)
grandmother(GM, C) :-
    female(GM),
    grandparent(GM, C).

% uncle(Uncle, Person)
uncle(U, P) :-
    brother(U, Parent),
    parent(Parent, P).

% aunt(Aunt, Person)
aunt(A, P) :-
    sister(A, Parent),
    parent(Parent, P).

% ---------------- ENTRY "EXPERT" PREDICATE ----------------
% relationship(X, Y, Relation) tries to "diagnose" what X is to Y

relationship(X, Y, father)       :- father(X, Y).
relationship(X, Y, mother)       :- mother(X, Y).
relationship(X, Y, brother)      :- brother(X, Y).
relationship(X, Y, sister)       :- sister(X, Y).
relationship(X, Y, grandfather)  :- grandfather(X, Y).
relationship(X, Y, grandmother)  :- grandmother(X, Y).
relationship(X, Y, uncle)        :- uncle(X, Y).
relationship(X, Y, aunt)         :- aunt(X, Y).
relationship(X, Y, grandparent)  :- grandparent(X, Y).
relationship(X, Y, sibling)      :- sibling(X, Y).

% If no relationship rule matches
relationship(X, Y, unknown) :-
    \+ relationship(X, Y, _SomeRelation).

% -------------- NICE PRINTING PREDICATE --------------
explain_relationship(X, Y) :-
    relationship(X, Y, Rel),
    Rel \= unknown,
    write(X), write(' is '), write(Rel), write(' of '), write(Y), nl.

explain_relationship(X, Y) :-
    relationship(X, Y, unknown),
    write('I cannot determine the relationship between '),
    write(X), write(' and '), write(Y), nl.
