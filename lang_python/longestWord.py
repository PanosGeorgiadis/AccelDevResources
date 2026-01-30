def LongestWord2(sentence: str):
    return max(filter(lambda x: x.isalnum(), sentence.split()), key=len)

print(LongestWord2(input()))