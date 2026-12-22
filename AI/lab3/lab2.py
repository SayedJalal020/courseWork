KB = [(["looks", "swims", "quacks"], "duck"),
      (["barks"], "dog"),
      (["hoots", "flies"], "owl")]

q = "duck"
count = [len(rule[0]) for rule in KB]
inferred = []
agenda = ["barks", "hoots", "looks", "swims", "quacks"]

print("Starting Forward Chaining...\n")

while agenda:
    p = agenda.pop(0)
    print(f"Popped from agenda: {p}")

    if p == q:
        print("\nGoal is entailed!")
        break

    if p not in inferred:
        inferred.append(p)

        for i in range(len(KB)):
            premise, consequent = KB[i]

            if p in premise:
                count[i] -= 1
                print(f"Decremented count for rule {KB[i]} → count is now {count[i]}")

                if count[i] == 0:
                    print(f"All premises for rule {KB[i]} are satisfied. Inferring {consequent}")
                    if consequent not in agenda and consequent not in inferred:
                        agenda.append(consequent)
                        print(f"Pushed {consequent} to agenda")
else:
    print("\nGoal is NOT entailed.")

print("\nFinal inferred symbols:", inferred)

