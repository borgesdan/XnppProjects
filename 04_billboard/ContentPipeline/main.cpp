#include <Xna/ContentPipeline/App.hpp>
#include <Xna/ContentPipeline/ContentCli.hpp>
#include "VegetationProcessor.hpp"

using namespace BillboardPipeline;

int main(int argc, char* argv[]) {	
	Xna::Pipeline::App::Register();
	Xna::Pipeline::App::GetProcessorRegistry().Add(VegetationProcessor(), "VegetationProcessor");	

	

	return Xna::Pipeline::ContentCli::Run(argc, argv);
}