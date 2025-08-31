#include <iostream>

using namespace std;


struct store_queries{
    int type;
    int l_cor,r_cor, height;
};

/// ////........... merge sort function
void mergeboth(int arr[], int l, int mid, int h){
    int n1 = mid-l+1;
    int n2 = h-mid;
    int temp1[100000];
    int temp2[100000];
    for(int i=0; i<n1; i++){
        temp1[i] = arr[l+i];
    }
    for(int i=0; i<n2; i++){
        temp2[i] = arr[mid+i+1];
    }
    int i=0; 
    int j=0;
    int ind = l;
    while(i<n1 && j<n2){
        if(temp1[i] <= temp2[j]){
            arr[ind] = temp1[i];
            ind++;
            i++;
        }
        else{
            arr[ind] = temp2[j];
            ind++;
            j++;
        }
    }
    for(i; i<n1; i++){
        arr[ind] = temp1[i];
        ind++;
    }
    for(j; j<n2; j++){
        arr[ind] = temp2[j];
        ind++;
    }
}

void mergesort(int arr[], int l, int h){
    if(l>=h){
        return;
    }
    int mid = (l+h)/2;
    mergesort(arr,l,mid);
    mergesort(arr,mid+1,h);
    mergeboth(arr,l,mid,h);
}

/// ////........... merge sort function



///////........... using struct to create segment tree with left and right pointer like binary search tree
/////// ........... storing two values max height and lazy data which is used during lazy propagation of segment tree

struct Treenode{
    int val,lazy;
    Treenode* left, *right;

    Treenode(){
        val = 0;
        lazy = 0;
        left = right = nullptr;
    }
};


/////........ return max value between a and b.
int max_val(int a, int b){
    if(a > b){
        return a;
    }
    else{
        return b;
    }
}

//////.......... creating a class for segment tree build and quering

class IIITH_silhouette{
    public:
        Treenode* root;
        int min_ind, max_ind;

        ////....... constructor for IIITH_silhouette.
        IIITH_silhouette(int l, int r){
            root = new Treenode();
            min_ind = l;
            max_ind = r;
        }
        void lazypropagate(int nl_cor, int nr_cor, int height){
            if(nl_cor > nr_cor){
                return;
            }
            lazypropagate(root, min_ind, max_ind, nl_cor, nr_cor, height);
        }
        void lazypropagate(Treenode* node, int min_ind, int max_ind, int nl_cor, int nr_cor, int height){
            if(node == NULL || nl_cor > max_ind || nr_cor < min_ind){
                return;
            }
            if(nl_cor <= min_ind && max_ind <= nr_cor){
                if(height >= node->val){
                    node->val = height;
                    node->lazy = height;
                }
                return;
            }
            update_children(node);
            int mid = (min_ind+max_ind)/2;
            lazypropagate(node->left, min_ind, mid, nl_cor, nr_cor, height);
            lazypropagate(node->right,mid+1,max_ind, nl_cor, nr_cor, height);
            node->val = max_val(node->left->val, node->right->val);

        }
        //////////////........... it updates children when a node is updated part of lazy propagation
        void update_children(Treenode* node){
            // cout << node->val << endl;
            if(node->left == NULL){
                node->left = new Treenode();
            }
            if(node->right == NULL){
                node->right = new Treenode();
            }
            if(node->lazy != 0){
                if(node->lazy > node->left->val){
                    node->left->val = node->lazy;
                    node->left->lazy = node->lazy;
                }
                if(node->lazy > node->right->val){
                    node->right->val = node->lazy;
                    node->right->lazy = node->lazy;
                }
                node->lazy=0;
            }
        }

        int find_height(int ind){
            int ans = find_height(root, min_ind, max_ind, ind);
            return ans;
        }
        /////////......... returns height at given index;
        int find_height(Treenode* node, int left, int right, int ind){
            if(node == NULL){
                return 0;
            }
            if(left == right){
                return node->val;
            }
            update_children(node);
            int mid = (left+right)/2;
            if(ind <= mid){
                return find_height(node->left, left, mid, ind);
            }
            else{
                return find_height(node->right, mid+1, right, ind);
            }
        }

};


///////////////////............... this function maps unique x axis points to indexs which--
// ---- we use in building segmnet tree.
int mapped_ind(int ind, int size, int arr[]){
    int i=0; 
    int j=size-1;
    while(i<=j){
        int mid = (i+j)/2;
        if(arr[mid] == ind){
            return mid;
        }
        else if(arr[mid] < ind){
            i = mid+1;
        }
        else{
            j = mid-1;
        }
    }
    return -1;  ///////....... this will never happen because we are finding index of already available coordinate.
}



//////////........... using seperate funtion to answer all the queries, this function add a node in segment tree when ever a type zero is given.
///////// ...... when type one query comes it finds height at x-cordinate and prints it's height.

void run_queries(int q, store_queries queries[], int arr[], int u_count, IIITH_silhouette &seg){
    for(int i=0; i<q; i++){
        int flag = queries[i].type;
        if(flag == 0){
            int x1 = mapped_ind(queries[i].l_cor, u_count, arr);
            int x2 = mapped_ind(queries[i].r_cor, u_count,arr);
            seg.lazypropagate(x1, x2-1, queries[i].height);
        }
        else{
            int prev = 0;
            for(int j=0; j<u_count-1; j++){
                int height = seg.find_height(j);
                if(prev != height){
                    cout << arr[j] << " " << height << endl;
                    prev = height;
                }

            }
            if(prev != 0){
                cout << arr[u_count-1] << " " << 0 << endl;
            }
            cout << endl;
        }
        
    }
}

int main(){
    int q;
    cin >> q;
    store_queries queries[q];
    int arr[2*100000];
    int c_count = 0;
    for(int i=0; i<q; i++){
        int flag;
        cin >> flag;
        queries[i].type = flag;
        if(queries[i].type == 0){
            int l_cor,r_cor, height;
            cin >> l_cor >> r_cor >> height;
            queries[i].l_cor = l_cor;
            queries[i].r_cor = r_cor;
            queries[i].height = height;
            arr[c_count++] = l_cor;
            arr[c_count++] = r_cor;
        }
    }

    if(c_count == 0){
        cerr << "Nothing to process" << endl;
        return 1;
    }

    ////////////................... sorting arr which has coordinates to get them in ascending order (using merge sort)
    mergesort(arr,0,c_count-1);
    int u_count = 0;
    int k=0;
    for(int i=1; i<c_count; i++){
        if(arr[i] != arr[k]){
            k++;
            arr[k] = arr[i];
        }
    }
    u_count = k+1;
    IIITH_silhouette seg(0, u_count-1); //// using coordinate compression values to range of segment tree.

    run_queries(q, queries, arr, u_count, seg);
    return 0;
    
}

