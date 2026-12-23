#pragma once

#include <cstdint>
#include <memory>
#include <random>
#include <string>
#include <Xna/ContentPipeline/Processors/ModelProcessor.hpp>

namespace BillboardPipeline {
	struct VegetationProcessor final : public Xna::Pipeline::ModelProcessor {
		int32_t BillboardsPerTriangle{ 23 };
		double TreeProbability{ 0.002 };
		double CatProbability{ 0.0001 };

		VegetationProcessor();

		void ApplyParameters(Xna::Pipeline::OpaqueDataDictionary const& parameters) override;
		Xna::Pipeline::ModelContent ProcessT(std::shared_ptr<Xna::Pipeline::NodeContent>& input, Xna::Pipeline::ContentProcessorContext& context) override;

	private:
		void GenerateVegetation(const std::shared_ptr<Xna::Pipeline::NodeContent>& node, Xna::Pipeline::ContentIdentity const& identity);

		static std::shared_ptr<Xna::Pipeline::GeometryContent> CreateVegetationGeometry(
			std::string const& textureFilename,
			float width,
			float height,
			float windAmount,
			Xna::Pipeline::ContentIdentity const& identity);

		void PickRandomPoint(
			Xna::Vector3 const& p1, Xna::Vector3 const& p2, Xna::Vector3 const& p3,
			Xna::Vector3 const& n1, Xna::Vector3 const& n2, Xna::Vector3 const& n3,
			Xna::Vector3& outPosition, Xna::Vector3& outNormal);

		void GenerateBillboard(
			Xna::Pipeline::MeshContent& mesh,
			Xna::Pipeline::GeometryContent& geometry,
			Xna::Vector3 const& position,
			Xna::Vector3 const& normal);

		double NextDouble();

		std::mt19937 m_rng;
		std::uniform_real_distribution<double> m_dist{ 0.0, 1.0 };
	};
}