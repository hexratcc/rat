// expect: 8
%:define DIGRAPH_VALUE 7
%:if DIGRAPH_VALUE == 7
%:define DIGRAPH_ENABLED 1
%:else
%:define DIGRAPH_ENABLED 0
%:endif
%:define JOIN(left, right) left %:%: right
%:define STRINGIFY(value) %: value
int JOIN(di, graph) = DIGRAPH_VALUE;
int main(void) <% int values<:2:> = <% 3, digraph %>; char *word = STRINGIFY(ok); return DIGRAPH_ENABLED * values<:1:> + (word<:0:> == 'o'); %>
