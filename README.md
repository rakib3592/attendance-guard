# attendance-guard

Many colleges require a minimum attendance (often 75%) to sit exams.
This small C program tells you how many classes you can still miss,
or how many you must attend in a row to get back on target.

## Use

    make
    ./attendance 30 36        # attended, total, target defaults to 75
    ./attendance 20 40 60     # custom target

## Test

    make test

Check your own college's rule: it may count attendance per subject or round differently.
