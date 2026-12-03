#include <iostream>
#include <fstream>
#include <vector>
#include <regex>
#include <memory>
#include <queue>
#include <chrono>

/*
void edit_data( MyClass *data )
{
	// 処理
	data->name = "A";
}


void edit_data( MyClass& data )
{
	// 処理
	data.name = "A";
}


void edit_data_array( int *data, int size ){
	// データ処理
}

void edit_data_vector( std::vector<int>& data ){
	// 処理
}


{
	std::lock_guard<std::mutex> lock( myMutex );
	// データ処理
} // -> ここでロック解除
*/

std::vector<std::string> fill_sides( const std::vector<std::string>& input )
{
	std::vector<std::string> output;
	uint32_t cnt = input.size();
	uint32_t start_cnt = 0;
	uint32_t end_cnt = cnt - 1;
	
	auto _start = std::chrono::high_resolution_clock::now();
	
	for( const std::string& str : input ){
		std::string part;
		std::string start_str(start_cnt++, '.' );
		std::string end_str(end_cnt--, '.' );
		
		part = start_str + str + end_str;
		std::cout << "line: " << part << std::endl;
		output.push_back( part );
	}
	
	auto _stop    = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::microseconds>( _stop - _start );
	cnt  = duration.count();
	std::cout << "Duration: " << cnt << std::endl;
	
	return output;
}


std::vector<std::string> rotate90( const std::vector<std::string>& input )
{
	std::vector<std::string> output;
	
	auto _start = std::chrono::high_resolution_clock::now();
	
	for( uint32_t i = 0; i < input[0].size()-1; i++ ){
		std::string part;
		for( const std::string& str : input ){
			part += str.at(i);
		}
		output.push_back( part );
	}
	
	auto _stop    = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::microseconds>( _stop - _start );
	uint32_t cnt  = duration.count();
	std::cout << "Duration: " << cnt << std::endl;
	
	return output;
}


int main( int argc, char** argv )
{	
	std::cout << "Hello World!" << std::endl;
	
	// XMAS search
	// search horizontally, vertically, diagonally and reverse too
	
	if( argc != 2 ){
		std::cout << "Usage: ./04 <input_file>" << std::endl;
		return -1;
	}
	
	std::ifstream file_handler;
	std::string line;
	std::vector<std::string> lines;
	
	file_handler.open( argv[1], std::ios::out );
	
	uint32_t total1 = 0;
	uint32_t h_cnt = 0;
	uint32_t rev_h_cnt = 0;
	while( std::getline( file_handler, line) ){
		//std::cout << line << std::endl;
		
		lines.push_back( line );
		
	}
	file_handler.close();
	
	/*for( const std::string& str : lines ){
		std::cout << str << std::endl;
	}*/
	std::cout << "Lines: " << lines.size() << std::endl;
	std::cout << "Lines[0]: " << lines[0].size() << std::endl;
	
	auto rotated = rotate90( lines );
	
	std::cout << "Lines: " << rotated.size() << std::endl;
	std::cout << "Lines[0]: " << rotated[0].size() << std::endl;
	
	for( const std::string& str : rotated ){
		std::cout << str << std::endl;
	}
	
	auto filled = fill_sides( lines );
	for( const std::string& str : filled ){
		std::cout << str << std::endl;
	}
	
	// check for horizontal
	for( std::string& str : lines ){
		std::regex rgx( "XMAS|SAMX" );
		std::regex_token_iterator<std::string::iterator> c{ str.begin(), str.end(), rgx };
		std::regex_token_iterator<std::string::iterator> rend;
		
		while( c != rend ) {
			//std::string str = *c++;
			//std::cout << str << std::endl;
			//std::cout << c->str() << std::endl;
			c++;
			total1++;
		}
		//break;
	}
	
	// check for vertical and diagonal
	for( uint32_t j = 0; j < lines.size()-3; j++ ){
		
		for( uint32_t i = 0; i < lines[j].size(); i++ ){
			char c = lines[j][i];
			
			if( lines[j][i] == 'X' && lines[j+1][i] == 'M' && lines[j+2][i] == 'A' && lines[j+3][i] == 'S' ){
				//std::cout << "XMAS!" << std::endl;
			}
			/*else if( c == 'S' ){
				
			}*/
		}
	}
	
	std::cout << "Part 1 Total: " << total1 << std::endl;
	
	auto _start = std::chrono::high_resolution_clock::now();
	
	// Part 2
	
	
	
	return 0;
}