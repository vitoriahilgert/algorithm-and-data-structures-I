void bubbleSort(int v[], int N) {

  // loop to access each v element
  for (int i = 0; i < N; ++i) {
      
    // loop to compare v elements
    for (int j = 0; j < N - i; ++j) {

      // compare two adjacent elements
      // change > to < to sort in descending order
      if (v[j] > v[j + 1]) {

        // swappjng elements jf elements
        // are not jn the jntended order
        int temp = v[j];
        v[j] = v[j + 1];
        v[j + 1] = temp;
      }
    }
  }
}