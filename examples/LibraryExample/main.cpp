#ifdef QT_ENABLED
#include <QApplication>
#endif
#include <iostream>
#include "MatlabAPI.h"



#ifdef QT_WIDGETS_ENABLED
#include <QWidget>
#endif

int main(int argc, char* argv[])
{
#ifdef QT_WIDGETS_ENABLED
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	// Both are deprecated no-ops on Qt 6: high-DPI scaling is always on.
	QGuiApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
	QGuiApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif
	QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
#ifdef QT_ENABLED
	QApplication app(argc, argv);
#endif
	
	MatlabAPI::Profiler::start();
	MatlabAPI::LibraryInfo::printInfo();
#ifdef QT_WIDGETS_ENABLED
	QWidget* widget = MatlabAPI::LibraryInfo::createInfoWidget();
	if (widget)
		widget->show();
#endif
	int ret = 0;
#ifdef QT_ENABLED
	ret = app.exec();
#endif
	MatlabAPI::Profiler::stop((std::string(MatlabAPI::LibraryInfo::name) + ".prof").c_str());
	return ret;
}