#include "WorldContext.h"
#include "AActor.h"
#include "xml/tinyxml.h"
#include "Component/UStaticMeshComponent.h"
#include "Component/UPointLightComponent.h"
#include "SubSystem/StaticMeshCache.h"
#include "Component/UCameraComponent.h"

void WorldContext::AddNode(AActor* _actor)
{
	AllActors.push_back(_actor);
}

void WorldContext::OpenLevel(string LevelName)
{
	TiXmlDocument doc(LevelName.c_str());
	if (!doc.LoadFile())
	{
		MessageBox(nullptr, L"¾¯¸æ", L"¼ÓÔØÊ§°Ü", MB_OK);
	}
	TiXmlElement* root = doc.FirstChildElement("World");
	TiXmlElement* Child = root->FirstChildElement("Actor");
	for (; Child != nullptr; Child = Child->NextSiblingElement("Actor"))
	{
		AActor* actor = new AActor;
		TiXmlElement* compNode = Child->FirstChildElement("Component");
		for (; compNode != nullptr; compNode = compNode->NextSiblingElement("Component"))
		{
			string type = compNode->Attribute("type");
			float x = atof(compNode->Attribute("x"));
			float y = atof(compNode->Attribute("y"));
			float z = atof(compNode->Attribute("z"));
			if (type == "mesh")
			{
				UStaticMeshComponent* m = CreateDefualtSubobject<UStaticMeshComponent>("mesh");
				m->SetMeshAsset(StaticMeshCache::GetInstance()->FIndStaticMeshAssetByID(compNode->Attribute("id")));
				m->SetupAttachment(actor);
				m->SetRelativeLocation(x, y, z);
			}
			else if (type == "pointLight")
			{
				float ar = atof(compNode->Attribute("ar"));
				float ag = atof(compNode->Attribute("ag"));
				float ab = atof(compNode->Attribute("ab"));
				float dr = atof(compNode->Attribute("dr"));
				float dg = atof(compNode->Attribute("dg"));
				float db = atof(compNode->Attribute("db"));
				float range = atof(compNode->Attribute("range"));
				float falloff = atof(compNode->Attribute("falloff"));
				UPointLightComponent* light = CreateDefualtSubobject<UPointLightComponent>("pointLight");
				light->SetupAttachment(actor);
				light->SetLightLocation(x, y, z);
				light->SetAmbientColor(ar, ag, ab);
				light->SetDiffuseColor(dr, dg, db);
				light->SetLightRange(range);
				light->SetLightFalloff(falloff); 
			}
			else if (type == "camera")
			{
				UCameraComponent* cameral = CreateDefualtSubobject<UCameraComponent>("camera");
				cameral->SetupAttachment(actor);
				cameral->SetCameraPosition(D3DXVECTOR3(x, y, z));
				int active = atoi(compNode->Attribute("active"));
				if (active)
				{
					cameral->SetCameraActive(active);
				}
				
			}

		}
	}
	
}

void WorldContext::SaveLevel(string LevelName)
{
	TiXmlDocument doc;
	TiXmlElement* root = new TiXmlElement("World");
	doc.LinkEndChild(root);
	for (int i = 0; i < AllActors.size(); i++)
	{
		TiXmlElement* actorNode = new TiXmlElement("Actor");
		actorNode->SetAttribute("x", AllActors[i]->GetActorLocation().x);
		actorNode->SetAttribute("y", AllActors[i]->GetActorLocation().y);
		actorNode->SetAttribute("z", AllActors[i]->GetActorLocation().z);
		actorNode->SetAttribute("roll", AllActors[i]->GetActorRotation().roll);
		actorNode->SetAttribute("pitch", AllActors[i]->GetActorRotation().pitch);
		actorNode->SetAttribute("yaw", AllActors[i]->GetActorRotation().yaw);
		actorNode->SetAttribute("sx", AllActors[i]->GetActorScaling().x);
		actorNode->SetAttribute("sy", AllActors[i]->GetActorScaling().y);
		actorNode->SetAttribute("sz", AllActors[i]->GetActorScaling().z);
		for (int j = 0; j < AllActors[i]->allSceneComponents.size(); j++)
		{
			TiXmlElement* compNode = new TiXmlElement("Component");
			string type = AllActors[i]->allSceneComponents[j]->name;
			if (type == "mesh")
			{
				compNode->SetAttribute("type", "mesh");
				compNode->SetAttribute("id", dynamic_cast<UStaticMeshComponent*>(AllActors[i]->allSceneComponents[j])->meshID.c_str());
				compNode->SetAttribute("x", dynamic_cast<UStaticMeshComponent*>(AllActors[i]->allSceneComponents[j])->GetWorldLocation().x);
				compNode->SetAttribute("y", dynamic_cast<UStaticMeshComponent*>(AllActors[i]->allSceneComponents[j])->GetWorldLocation().y);
				compNode->SetAttribute("z", dynamic_cast<UStaticMeshComponent*>(AllActors[i]->allSceneComponents[j])->GetWorldLocation().z);
			}
			else if (type == "pointLight")
			{
				compNode->SetAttribute("type", "pointLight");
				compNode->SetAttribute("x", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetLightLocation().x);
				compNode->SetAttribute("y", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetLightLocation().y);
				compNode->SetAttribute("z", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetLightLocation().z);
				compNode->SetAttribute("ar", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetAmbientColor().r);
				compNode->SetAttribute("ag", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetAmbientColor().g);
				compNode->SetAttribute("ab", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetAmbientColor().b);
				compNode->SetAttribute("dr", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetDiffuseColor().r);
				compNode->SetAttribute("dg", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetDiffuseColor().g);
				compNode->SetAttribute("db", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetDiffuseColor().b);
				compNode->SetAttribute("range", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetLightRange());
				compNode->SetAttribute("falloff", dynamic_cast<UPointLightComponent*>(AllActors[i]->allSceneComponents[j])->GetLightFalloff());
				
			}
			else if (type == "camera")
			{
				compNode->SetAttribute("type", "camera");
				compNode->SetAttribute("x", dynamic_cast<UCameraComponent*>(AllActors[i]->allSceneComponents[j])->GetCameraPosition().x);
				compNode->SetAttribute("y", dynamic_cast<UCameraComponent*>(AllActors[i]->allSceneComponents[j])->GetCameraPosition().y);
				compNode->SetAttribute("z", dynamic_cast<UCameraComponent*>(AllActors[i]->allSceneComponents[j])->GetCameraPosition().z);
				bool active = dynamic_cast<UCameraComponent*>(AllActors[i]->allSceneComponents[j])->GetCameraActive();
				if (active)
				{
					compNode->SetAttribute("active", "1");
				}
				else
				{
					compNode->SetAttribute("active", "0");
				}
			}
			actorNode->LinkEndChild(compNode);
		}
		root->LinkEndChild(actorNode);
	}
	doc.SaveFile(LevelName.c_str());
}

void WorldContext::BeginPlay()
{
	for (int i = 0; i < AllActors.size(); i++)
	{
		AllActors[i]->BeginPlay();
	}
}

void WorldContext::Tick(float dt)
{
	for (int i = 0; i < AllActors.size(); i++)
	{
		AllActors[i]->Tick(dt);
	}
}

void WorldContext::Render()
{
	for (int i = 0; i < AllActors.size(); i++)
	{
		AllActors[i]->Render();
	}
}
