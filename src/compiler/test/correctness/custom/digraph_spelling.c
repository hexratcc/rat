// expect: 0
// a digraph keeps its spelling, so < and % paste to <%
#define glue(x, y) x##y
#define str(x) #x
#define xstr(x) str(x)
#define pasteOperator(x, y) x %:%: y
int strcmp(const char *, const char *);
int main(void) glue(<, %)
	int a glue(<, :) 1 glue(:, >) = glue(<, %) 0 glue(%, >);
	return a[0] || strcmp(str(<: :> <% %> %: %:%:), "<: :> <% %> %: %:%:") || strcmp(xstr(pasteOperator(<, :)), "<:");
glue(%, >)
