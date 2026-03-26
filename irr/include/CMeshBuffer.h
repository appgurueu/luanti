// Copyright (C) 2002-2012 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#pragma once

#include <cassert>
#include <vector>
#include "EPrimitiveTypes.h"
#include "IMeshBuffer.h"
#include "CVertexBuffer.h"
#include "IndexBuffer.h"
#include "S3DVertex.h"

namespace scene
{

class CMeshBuffer final : public IMeshBuffer
{
public:
	//! Default constructor for empty meshbuffer
	CMeshBuffer() : Vertices(new SVertexBuffer()), Indices(new IndexBuffer())
	{}

	//! Get material of this meshbuffer
	/** \return Material of this buffer */
	const video::SMaterial &getMaterial() const override
	{
		return Material;
	}

	//! Get material of this meshbuffer
	/** \return Material of this buffer */
	video::SMaterial &getMaterial() override
	{
		return Material;
	}

	const scene::IVertexBuffer *getVertexBuffer() const override
	{
		return Vertices.get();
	}

	scene::IVertexBuffer *getVertexBuffer() override
	{
		return Vertices.get();
	}

	const scene::IndexBuffer *getIndexBuffer() const override
	{
		return Indices.get();
	}

	scene::IndexBuffer *getIndexBuffer() override
	{
		return Indices.get();
	}

	//! Get the axis aligned bounding box
	/** \return Axis aligned bounding box of this buffer. */
	const core::aabbox3d<f32> &getBoundingBox() const override
	{
		return BoundingBox;
	}

	//! Set the axis aligned bounding box
	/** \param box New axis aligned bounding box for this buffer. */
	//! set user axis aligned bounding box
	void setBoundingBox(const core::aabbox3df &box) override
	{
		BoundingBox = box;
	}

	//! Recalculate the bounding box.
	/** should be called if the mesh changed. */
	void recalculateBoundingBox() override
	{
		if (Vertices->getCount()) {
			BoundingBox.reset(Vertices->getPosition(0));
			const u32 vsize = Vertices->getCount();
			for (u32 i = 1; i < vsize; ++i)
				BoundingBox.addInternalPoint(Vertices->getPosition(i));
		} else
			BoundingBox.reset(0, 0, 0);
	}

	//! Append the vertices and indices to the current buffer
	void append(const video::S3DVertex *vertices, u32 numVertices, const u16 *indices, u32 numIndices) override
	{
		const u32 vertexCount = getVertexCount();
		appendVertices(vertices, numVertices);
		Indices->data.append(indices, indices + numIndices, vertexCount);
	}

	//! Append the vertices and indices to the current buffer
	void append(const video::S3DVertex *vertices, u32 numVertices, const IndexVector &indices)
	{
		const u32 vertexCount = getVertexCount();
		appendVertices(vertices, numVertices);
		Indices->data.append(indices, vertexCount);
	}

	//! Append the vertices and indices to the current buffer
	/** If this buffer is still empty, the index storage is taken over without a copy. */
	void append(const video::S3DVertex *vertices, u32 numVertices, IndexVector &&indices)
	{
		const u32 vertexCount = getVertexCount();
		appendVertices(vertices, numVertices);
		if (vertexCount == 0 && Indices->data.empty())
			Indices->data = std::move(indices);
		else
			Indices->data.append(indices, vertexCount);
	}

	//! Describe what kind of primitive geometry is used by the meshbuffer
	void setPrimitiveType(E_PRIMITIVE_TYPE type) override
	{
		PrimitiveType = type;
	}

	//! Get the kind of primitive geometry which is used by the meshbuffer
	E_PRIMITIVE_TYPE getPrimitiveType() const override
	{
		return PrimitiveType;
	}

	//! Material for this meshbuffer.
	video::SMaterial Material;
	//! Vertex buffer
	irr_ptr<SVertexBuffer> Vertices;
	//! Index buffer
	irr_ptr<IndexBuffer> Indices;
	//! Bounding box of this meshbuffer.
	core::aabbox3d<f32> BoundingBox{{0, 0, 0}};
	//! Primitive type used for rendering (triangles, lines, ...)
	E_PRIMITIVE_TYPE PrimitiveType = EPT_TRIANGLES;

private:

	void appendVertices(const video::S3DVertex *vertices, u32 numVertices)
	{
		// Appending a buffer to itself is not supported.
		// (Two empty buffers may both have a null data pointer.)
		assert(numVertices == 0 || vertices != getVertices());

		const u32 vertexCount = getVertexCount();

		Vertices->Data.insert(Vertices->Data.end(), vertices, vertices + numVertices);
		for (u32 i = vertexCount; i < getVertexCount(); i++)
			BoundingBox.addInternalPoint(Vertices->getPosition(i));
		Vertices->Data.insert(Vertices->Data.end(), vertices, vertices + numVertices);
		for (u32 i = vertexCount; i < getVertexCount(); i++)
			BoundingBox.addInternalPoint(Vertices->getPosition(i));
	}
};

using SMeshBuffer = CMeshBuffer; // TODO rename
} // end namespace scene
