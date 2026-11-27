/* S.'s Brainfuck Interpreter
 * 08.03.25                          */

#include <iostream>
#include <string>
#include <cstring>
#include <array>

int main(int argc, char **argv) {
	if (argc != 2) { 
		std::cout << "Usage: bf <code>" << std::endl;
		std::cout << "Try running this:\n" << \
R"(  ++++++++[>++++[>++>+++>+++>+<<<<-]>+>
  +>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<
  .+++.------.--------.>>+.>++.)" << std::endl;
		return 1;
	}

	const std::size_t sz{0xff};

	std::array<char, sz> data; // Memory.
	char* dp {&data.front()};
	std::array<char, sz> inst; // Instructions.
	char* ip {&inst.front()};

	/* An array of pointers. Each pointer in it will point to a beginning-of-loop-
	 * indicating opening bracket ('[') in inst. Pointers closer to the back of
	 * the array point to deeper loops, e.g. if inst is "+++[--[+]]" then loop[0]
	 * must point to the [ following the 3 +'s and loop[1] the one folowing the
	 * 2 -'s.*/

	std::array<char*, sz> loop;
	/* It must be decremented, so that it may be simply incremented
	 * upon each discovery of a new [, no matter where lp is. */
	char** lp {&loop[0] - 1};

	data.fill(0);
	inst.fill(0);
	loop.fill(nullptr);

	for (std::size_t i{0}; i < strlen(argv[1]); ++i)
		inst[i] = argv[1][i];

	for (;ip <= &inst.back() && *ip; ++ip) {
		if ((dp < &data.front()) || (dp > &data.back())) {
			std::cout << "Out of range; exiting..." << std::endl;
			break;
		}

		switch (*ip) {
			case '>':
				++dp;
				break;
			case '<':
				--dp;
				break;
			case '+':
				++*dp;
				break;
			case '-':
				--*dp;
				break;

			case '.':
				std::cout << *dp;
				break;

			case ',': {
				/* Take a string from stdin and assign only
				 * its first character to *dp. The rest of
				 * the string is ignored. */
				std::string s;
				std::cout << '>'; // Input prompt.
				std::cin >> s;
				*dp = s[0];
				break; }

			case '[':
				*++lp = ip;
				if (*dp) break;
				// Skip to the closing ']'.
				else for (; *ip != ']'; ++ip) {}
				++ip;
				break;

			case ']':
				if (*dp) ip = *lp;
				else --lp;
				break;

			default: break;
		}
	}
}
