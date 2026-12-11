#include "RegisterConfigLoader.h"
#include "JsonReader.h"

#include <expected>
#include <string>

#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

namespace registerConfigLoader
{
	RegisterConfig read()
	{
		std::string fileName = "RegisterConfig.json";

		RegisterConfig config{};
		const auto result = jsonReader::getQJsonObj(fileName);
		
		if (!result.has_value())
			switch (result.error())
			{
			case jsonReader::Exception::missingJsonObject:
				qDebug() << fileName << ": " << "No JSON object found";
				break;
			case jsonReader::Exception::openingFileFailed:
				qDebug() << fileName << ": " << "Failed opening file";
				break;
			case jsonReader::Exception::parsingJsonFailed:
				qDebug() << fileName << ": " << "Failed parsing JSON document";
				break;

			qDebug() << "Returning default object";
			return config;
			}
			
		QJsonObject jsonObj = result.value();

		config.foreignShare	= jsonObj["foreignShare"].toDouble();
		
		qDebug() << config;
		
		return config;
	}
}