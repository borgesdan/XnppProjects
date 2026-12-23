#include "VegetationProcessor.hpp"

#include <filesystem>
#include <stdexcept>
#include <iostream>

using namespace Xna;
using namespace Pipeline;

namespace BillboardPipeline {
	namespace {
		Vector3 Barycentric(
			Vector3 const& v1,
			Vector3 const& v2,
			Vector3 const& v3,
			float a,
			float b) noexcept {
			const float c = 1.0f - a - b;
			return Vector3(
				c * v1.X + a * v2.X + b * v3.X,
				c * v1.Y + a * v2.Y + b * v3.Y,
				c * v1.Z + a * v2.Z + b * v3.Z
			);
		}
	}

	VegetationProcessor::VegetationProcessor()
		: m_rng(std::random_device{}()) {
		PremultiplyTextureAlpha = false;
	}

	double VegetationProcessor::NextDouble() {
		return m_dist(m_rng);
	}

	void VegetationProcessor::ApplyParameters(OpaqueDataDictionary const& parameters) {
		auto dict = parameters;
		BillboardsPerTriangle = dict.GetValue<int32_t>("BillboardsPerTriangle", BillboardsPerTriangle);
		TreeProbability = dict.GetValue<double>("TreeProbability", TreeProbability);
		CatProbability = dict.GetValue<double>("CatProbability", CatProbability);

		ModelProcessor::ApplyParameters(parameters);
	}

	ModelContent VegetationProcessor::ProcessT(
		std::shared_ptr<NodeContent>& input,
		ContentProcessorContext& context) {
		if (!input) {
			throw std::invalid_argument("input");
		}

		GenerateVegetation(input, input->Identity);

		return ModelProcessor::ProcessT(input, context);
	}

	void VegetationProcessor::GenerateVegetation(
		const std::shared_ptr<NodeContent>& node,
		ContentIdentity const& identity) {
		if (!node) {
			return;
		}

		for (const auto& child : node->Children) {
			GenerateVegetation(child, identity);
		}

		auto mesh = std::dynamic_pointer_cast<MeshContent>(node);
		if (!mesh) {
			return;
		}

		auto grass = CreateVegetationGeometry("grass.tga", 5.0f, 5.0f, 1.0f, identity);
		auto trees = CreateVegetationGeometry("tree.tga", 12.0f, 12.0f, 0.5f, identity);
		auto cats = CreateVegetationGeometry("cat.tga", 5.0f, 5.0f, 0.0f, identity);

		auto vegetationMesh = std::make_shared<MeshContent>();
		vegetationMesh->Name = "Billboards";
		vegetationMesh->Identity = identity;
		vegetationMesh->Parent = mesh.get();

		for (const auto& geometry : mesh->Geometry) {
			if (!geometry || !geometry->Vertices.HasNormals()) {
				continue;
			}

			const auto& indices = geometry->Indices;
			const auto& positions = geometry->Vertices.Positions;
			const auto& normals = geometry->Vertices.Normals;

			for (size_t triangle = 0; triangle + 2 < indices.size(); triangle += 3) {
				const auto i1 = static_cast<size_t>(indices[triangle]);
				const auto i2 = static_cast<size_t>(indices[triangle + 1]);
				const auto i3 = static_cast<size_t>(indices[triangle + 2]);

				for (int32_t count = 0; count < BillboardsPerTriangle; ++count) {
					Vector3 position{};
					Vector3 normal{};

					PickRandomPoint(
						positions[i1], positions[i2], positions[i3],
						normals[i1], normals[i2], normals[i3],
						position, normal);

					std::shared_ptr<GeometryContent> billboardType;

					if (NextDouble() < TreeProbability) {
						billboardType = trees;
						normal = Vector3::Up();
					}
					else if (NextDouble() < CatProbability) {
						billboardType = cats;
					}
					else {
						billboardType = grass;
					}

					GenerateBillboard(*vegetationMesh, *billboardType, position, normal);
				}
			}
		}

		grass->Parent = vegetationMesh.get();
		trees->Parent = vegetationMesh.get();
		cats->Parent = vegetationMesh.get();

		vegetationMesh->Geometry.push_back(std::move(grass));
		vegetationMesh->Geometry.push_back(std::move(trees));
		vegetationMesh->Geometry.push_back(std::move(cats));

		mesh->Children.push_back(std::move(vegetationMesh));
	}

	std::shared_ptr<GeometryContent> VegetationProcessor::CreateVegetationGeometry(
		std::string const& textureFilename,
		float width,
		float height,
		float windAmount,
		ContentIdentity const& identity) {
		auto geometry = std::make_shared<GeometryContent>();
		geometry->Identity = identity;

		// Usa MaterialContent base (já possui Textures e OpaqueData).
		// Caso você adicione EffectMaterialContent/BillboardWriter depois, troque aqui.
		auto material = std::make_shared<Xna::Pipeline::EffectMaterialContent>();
		material->Identity = identity;
		material->EffectName = "Billboard";

		const std::filesystem::path directory = identity.SourceFileName.parent_path();
		const std::filesystem::path fullTexturePath = (directory / textureFilename).lexically_normal();

		material->Texture(Xna::Pipeline::ExternalReference<Xna::Pipeline::TextureContent>(fullTexturePath));
		material->OpaqueData.Add("BillboardWidth", width);
		material->OpaqueData.Add("BillboardHeight", height);
		material->OpaqueData.Add("WindAmount", windAmount);

		geometry->Material = std::move(material);
		
		return geometry;
	}

	void VegetationProcessor::PickRandomPoint(
		Vector3 const& p1, Vector3 const& p2, Vector3 const& p3,
		Vector3 const& n1, Vector3 const& n2, Vector3 const& n3,
		Vector3& outPosition, Vector3& outNormal) {
		float a = static_cast<float>(NextDouble());
		float b = static_cast<float>(NextDouble());

		if (a + b > 1.0f) {
			a = 1.0f - a;
			b = 1.0f - b;
		}

		outPosition = Barycentric(p1, p2, p3, a, b);
		outNormal = Barycentric(n1, n2, n3, a, b);
		outNormal.Normalize();
	}

	void VegetationProcessor::GenerateBillboard(
		MeshContent& mesh,
		GeometryContent& geometry,
		Vector3 const& position,
		Vector3 const& normal) {
		auto& vertices = geometry.Vertices;

		const auto positionIndex = static_cast<int32_t>(mesh.Positions.size());
		mesh.Positions.push_back(position);

		const auto index = static_cast<int32_t>(vertices.Positions.size());
		const float randomValue = static_cast<float>(NextDouble()) * 2.0f - 1.0f;

		constexpr Vector2 uvs[4] = {
			Vector2(0.0f, 0.0f),
			Vector2(1.0f, 0.0f),
			Vector2(1.0f, 1.0f),
			Vector2(0.0f, 1.0f)
		};

		for (int i = 0; i < 4; ++i) {
			vertices.Positions.push_back(position);
			vertices.PositionIndices.push_back(positionIndex);
			vertices.Normals.push_back(normal);
			vertices.TextureCoordinates.push_back(uvs[i]);
			vertices.RandomValues.push_back(randomValue);
		}

		geometry.Indices.push_back(index + 0);
		geometry.Indices.push_back(index + 1);
		geometry.Indices.push_back(index + 2);

		geometry.Indices.push_back(index + 0);
		geometry.Indices.push_back(index + 2);
		geometry.Indices.push_back(index + 3);
	}
}