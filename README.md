# DSAPS ASSIGNMENT-1
---
## EXEUTION FORMAT:
- 2nd question input format. even though program will work the same if input is given directly in terminal one query at a time but below format it is preferable. 

  **input format**:  ./a.out < input_file.txt. (input file is where all the input is stored.)

- 3rd question input format.

  **input format**: 
  - ./a.out
  - ./a.out < input_file.txt.

---
## QUESTION -2 


> we have to implement trie data structure.
- Initially i have pushed all the words in a trie data structure using strcutures.
Each node stores an array of 26 pointers and a flag to mark the whether is this the end of the word or not.

- 2.1 whenever i see type 1 query i'll search the trie and return 1 if i found the and wrod else return false. 

    complexity : O(L) , L = length of the word.

- 2.2 whenever i see type 2 query iam traversing along with given prefix and using DFS recursion to collect all the possible words with this prefix.

    Complexity : O(nL), L = length of word and n = number of words
 this is worst case when all words share same prefix in general O(p + k) where, p = length of prefix and k = subtrees of that decendent.  

 - 2.3 whenever i see type 2 query i am creating dp row for input word. and i am traversing through trie if node ends and DP distance is lessthan 3 and pushing it to my ans array. every time checking wheather minimum value in the DP and if that is already grater than 3 skipping that word that is recursion is cut off.

     Complexity : O(N*M) where N= no fo words in trie, M = length of given input word. 
 ---
## QUESTION-3
> we have to create a Silhouette and maintain that Silhouette efficiently and answer queries about its shape. You will be
given the initial positions and heights of all banners, followed by a sequence of updates and silhouette print
requests

- Impletented Segment Tree using strcut and each node stores val, lazy.

- taken array of structs and pushed all the queries into that array of structs where in each struct stores type, left coordinate, right coordinate and height.

- taken an array to store coordinates of size 2\*10^5 (because atmost there can be 2\*10^5).

- sorted the coordinates array using merge sort, removed duplicates and taken count of unique coordinates.

- building tree from [0....uniquecoordinate count), (this is known as co ordrinate compression where we are mapping originl oordinates to indices of the sorted unique array).

- when a new building is added into tree, i am going to update the from [x1, x2) with the node->value and node->lazy height with new height.

- During output printing we scan all the cooardinates and print a point when the height changes.

- **Complexity** : giving compexity for all queries.
    - sorting : O(NlogN) where N= number of coordinates
    - updates : O(Q\*logU) where U = number of unique coordinates, Q= number of queries.
    - printing : O(Q\*N) where N = number of unique coordinates, Q= number of queries.

---

# THANK YOU FOR READING
