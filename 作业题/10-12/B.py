word = input().strip()
N = int(input().strip())
index = int(input())

papers = []

word_to_papers = {}
words = {}

for i in range(N):
    paper = input()
    papers.append(paper)
    for w in paper.split():
        if w not in words:
            words[w] = 1
        else:
            words[w] += 1

        if w not in word_to_papers:
            word_to_papers[w] = []
            word_to_papers[w].append(i + 1)
        else:
            if i + 1 not in word_to_papers[w]:
                word_to_papers[w].append(i + 1)

if word in word_to_papers:
    paper_list = word_to_papers[word]
    for i in paper_list:
        print(i, end=" ")
    print()
else:
    print(-1)

words_count = list(words.items())
words_count.sort(key=lambda x: (-x[1], x[0]))

print(words_count[index - 1][1])
