import sys

def generateParenthesis(n: int) -> list[str]:
	def dfs(left, right, s):
		if len(s) == n * 2:
			res.append(s)
			return 

		if left < n:
			dfs(left + 1, right, s + '(')

		if right < left:
			dfs(left, right + 1, s + ')')

	res = []
	dfs(0, 0, '')
	return res

if __name__ == "__main__":
    
    try:
        print(generateParenthesis(3))
    except ValueError as e:
        print(e, file=sys.stderr)
        sys.exit(1)