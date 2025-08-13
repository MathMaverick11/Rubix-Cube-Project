#include<bits/stdc++.h>
#include "../Model/RubiksCube.h"

#ifndef RUBIKS_CUBE_SOLVER_BFSSOLVER_H // if the file is not defined now
#define RUBIKS_CUBE_SOLVER_BFSSOLVER_H // define it now

// typename T : Rubiks Cube representation used
// typename H : Corresponding hash function

template<typename T, typename H>
class BFSSolver
{

private:
	vector<RubiksCube::MOVE> moves; // Stores the sequence of moves to solve the cube
	unordered_map<T, bool, H> visited; // Keeps the track of visited cube states
	unordered_map<T, RubiksCube::MOVE, H> move_done;  // For each visited state, stores which moves was used to reach it

	T bfs()
	{
		queue<T>q;
		q.push(rubiksCube);
		visited[rubiksCube] = true;

		while(!q.empty())
		{

			T node = q.front(); // taking the first node
			q.pop();	// following the bfs process
			if (node.isSolved())
			{
				return node;	// if it's solved, return it immediately
			}

			for(int i=0;i<18;i++)
			{
				 // try all 18 possible moves (U, U' , U2, ..)
				 auto curr_move = RubiksCube::MOVE(i);
				 node.move(curr_move); // apply move to current node
				 if (!visited[node])
				 {
				 	 visited[node] = true; // mark the new state as visited
				 	 move_done[node] = curr_move;	// store how we got here (for backtracking)
				 	 q.push(node);	// add new state to queue
				 }
				 node.invert(curr_move); // undo the current move done for the backtracking
			}

		}
		return rubiksCube;
	}

public:
	T rubiksCube;

	BFSSolver(T _rubikscube)
	{
		rubiksCube = _rubiksCube;
	}

	// performs the  BFS and returns the vector of moves done to solve the cube
	vector<RubiksCube::MOVE> solve()
	{
		T solved_cube = bfs();
		assert(solved_cube.isSolved());
		T curr_cube = solved_cube;
		while (!(curr_cube == rubiksCube))
		{
			RubiksCube::MOVE curr_move = move_done[curr_cube];
			moves.pb(curr_move);
			curr_cube.invert(curr_move);
		}
		rubiksCube = solved_cube;
		reverse(moves.begin(),moves.end());
		return moves;
	}
};

#endif // RUBIKS_CUBE_SOLVER_BFSSOLVER_H
