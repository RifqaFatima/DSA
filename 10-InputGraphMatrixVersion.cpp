//Q9) BUT DO THE REPRESENTATION IN MATRIX FORM.
 ifstream infile("input.txt");
    
    int vertex;
    infile>>vertex;
    
    graph g1(vertex);
    
    for(int i=0; i<vertex; i++){
        for(int j=0; j<vertex; j++){
            infile>>g1.adjMatrix[i][j];
        }
    }
    
    infile.close();
    g1.display();