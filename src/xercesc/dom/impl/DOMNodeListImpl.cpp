/*
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.
 * The ASF licenses this file to You under the Apache License, Version 2.0
 * (the "License"); you may not use this file except in compliance with
 * the License.  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
 * $Id$
 */


#include <xercesc/util/XercesDefs.hpp>
#include "DOMNodeListImpl.hpp"
#include "DOMCasts.hpp"
#include "DOMDocumentImpl.hpp"

namespace XERCES_CPP_NAMESPACE {


DOMNodeListImpl::DOMNodeListImpl(DOMParentNode *node)
:   fNode(node)
{
}


DOMNodeListImpl:: ~DOMNodeListImpl()
{
}


// Only lists longer than this get a cache entry; shorter lists cost no memory
// and are walked from the first child, as before.
static const XMLSize_t gDirectWalkLimit = 16;

// The cached position for this list, or 0 if the list has no owner document
// (a document type created outside any document) and must not use the cache.
//
// A position stays valid because every change to a parent's children goes
// through DOMParentNode::changed(), and DOMDocumentImpl::release() forgets it
// when the parent's storage is put up for reuse.
static DOMDocumentImpl::ChildListPosition* cachedPosition(const DOMParentNode* node, bool create)
{
    DOMDocumentImpl* doc = (DOMDocumentImpl*)node->fOwnerDocument;
    return doc ? doc->getChildListPosition(node->fContainingNode, create) : 0;
}


XMLSize_t DOMNodeListImpl::getLength() const{
    if (!fNode)
        return 0;

    DOMDocumentImpl::ChildListPosition* pos = cachedPosition(fNode, false);
    if (pos && pos->fLength != 0)
        return pos->fLength;

    XMLSize_t count = 0;
    for (DOMNode *node = fNode->fFirstChild; node != 0; node = castToChildImpl(node)->nextSibling)
        ++count;

    // Remember the length of long lists only
    if (count > gDirectWalkLimit) {
        if (!pos)
            pos = cachedPosition(fNode, true);
        if (pos)
            pos->fLength = count;
    }
    return count;
}


static XMLSize_t distance(XMLSize_t a, XMLSize_t b)
{
    return a > b ? a - b : b - a;
}

DOMNode *DOMNodeListImpl::item(XMLSize_t index) const{
    if (!fNode)
        return 0;

    DOMDocumentImpl::ChildListPosition* pos =
        index < gDirectWalkLimit ? 0 : cachedPosition(fNode, false);

    // Start from the first child, or from the last node read if that is nearer
    XMLSize_t i = 0;
    DOMNode *node = fNode->fFirstChild;
    if (pos && pos->fNode && distance(index, pos->fIndex) < index) {
        i = pos->fIndex;
        node = pos->fNode;
    }
    for (; i < index && node != 0; ++i)
        node = castToChildImpl(node)->nextSibling;
    for (; i > index; --i)
        node = castToChildImpl(node)->previousSibling;

    // Remember where long lists were read (a node at this index makes it long)
    if (node != 0 && index >= gDirectWalkLimit) {
        if (!pos)
            pos = cachedPosition(fNode, true);
        if (pos) {
            pos->fIndex = i;
            pos->fNode = node;
        }
    }
    return node;
}

}
