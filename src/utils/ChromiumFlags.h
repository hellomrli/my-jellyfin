#ifndef CHROMIUMFLAGS_H
#define CHROMIUMFLAGS_H

#include <QString>

struct ChromiumFlagsOptions
{
  bool disableGpu = false;
  bool disableGpuCompositing = false;
  QString gpuRasterization = QStringLiteral("default");
  bool disablePinch = false;
  bool ignoreCertificateErrors = false;
  int jsHeapLimitMB = 0;
  int primaryPointerType = 0;
  int availablePointerTypes = 0;
};

QString chromiumFlags(const QString& existing, const ChromiumFlagsOptions& options);

#endif
